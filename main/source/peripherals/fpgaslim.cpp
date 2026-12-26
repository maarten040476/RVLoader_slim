#include <string>
#include <string.h>
#include <malloc.h>
#include <gccore.h>
#include <unistd.h>
#include <ogc/lwp_watchdog.h>
#include <ogc/machine/processor.h>
#include "i2c.h"
#include "fpgaslim.h"
#include "main.h"

//Your FPGA (I2C slave)
#define FPGA_ADDR (0x23 << 1)

#define FPGA_BLOCK_SIZE     0x100UL     //256 bytes per SPI flash page
#define FPGA_PAYLOAD_ADDR   0x200000UL
#define FLASH_RETRIES       20

#define CMD_GETVER              0x00
#define CMD_BOOTBL              0x01
#define CMD_WRITEFLASH          0xF0
#define CMD_BOOTPAYLOAD         0xF2
#define ERR_NONE                0x00
#define ERR_WRONGCRC            0xFC
#define I2C_DELAY_NORMAL        10
#define I2C_DELAY_UPDATE    4
#define STACKSIZE 8192

namespace FPGASLIM {
static lwp_t updateThreadHandle;
static u8* updateThreadStack = NULL;
static mutex_t updateMutex = 0;

static bool updating = false;
static u32 updateProgress = 0;
static bool updateSuccess = false;
static std::string updatePath;

static void lock() {
    if (!updateMutex)
        LWP_MutexInit(&updateMutex, false);
    LWP_MutexLock(updateMutex);
}

bool isConnected() {
    static bool found = false;
    if (found || isRunningOnDolphin())
        return found;

    u32 level;
    _CPU_ISR_Disable(level);
    i2c_start();
    found = i2c_sendByte(FPGA_ADDR);
    i2c_stop();
    _CPU_ISR_Restore(level);
    return found;
}

u32 getUpdateProgress() {
    lock();
    u32 temp = updateProgress;
    LWP_MutexUnlock(updateMutex);
    return temp;
}

bool isUpdating() {
    lock();
    bool temp = updating;
    LWP_MutexUnlock(updateMutex);
    return temp;
}

bool hasUpdateSucceeded() {
    lock();
    bool temp = updateSuccess;
    LWP_MutexUnlock(updateMutex);
    return temp;
}

static void* fpgaUpdateThread(void* arg) {
    u8 error;
    u8 tempBuffer[5 + FPGA_BLOCK_SIZE];
    u8 unlockBuffer[8] = {'S', 'L', 'I', 'M', 'F', 'P', 'G', 'A'};
    const u8 FPGAMagic[8] = {'S', 'L', 'I', 'M', 'F', 'P', 'G', 'A'};
    u8 magic[8];
    u8 writeFlashError;

    printf("FPGA update thread started\n");
    u8 verBuffer[3];
    u16 version;
    u16 minVer;
    u16 majVer;

    FILE* fp = fopen(updatePath.c_str(), "rb");
    if (!fp) {
        LWP_MutexLock(updateMutex);
        updateSuccess = false;
        updating = false;
        LWP_MutexUnlock(updateMutex);
        return NULL;
    }

    // 1. Verify "SLIMFPGA" magic header
    if (fread(magic, 1, sizeof(magic), fp) != sizeof(magic) || memcmp(magic, FPGAMagic, sizeof(magic))) {
        fclose(fp);
        LWP_MutexLock(updateMutex);
        updateSuccess = false;
        updating = false;
        LWP_MutexUnlock(updateMutex);
        return NULL;
    }

    // 2. Verify exact block-aligned payload size (reject empty or truncated files)
    fseek(fp, 0, SEEK_END);
    long fileLen = ftell(fp);
    if (fileLen <= (long)sizeof(magic)) {
        fclose(fp);
        LWP_MutexLock(updateMutex);
        updateSuccess = false;
        updating = false;
        LWP_MutexUnlock(updateMutex);
        return NULL;
    }
    u32 size = (u32)fileLen - sizeof(magic);
    if (size == 0 || (size % (FPGA_BLOCK_SIZE + 2)) != 0) {
        printf("FPGA update failed: invalid file size (%u bytes)\n", size);
        fclose(fp);
        LWP_MutexLock(updateMutex);
        updateSuccess = false;
        updating = false;
        LWP_MutexUnlock(updateMutex);
        return NULL;
    }
    fseek(fp, sizeof(magic), SEEK_SET);

    // 3. Check FPGA presence and request flash/bootloader mode
    printf("Reading FPGA version\n");
    i2c_readBuffer(FPGA_ADDR, CMD_GETVER, &error, verBuffer, 3);
    if (error) {
        printf("FPGA not responding on I2C\n");
        fclose(fp);
        LWP_MutexLock(updateMutex);
        updateSuccess = false;
        updating = false;
        LWP_MutexUnlock(updateMutex);
        return NULL;
    }
    version = verBuffer[1] | (verBuffer[2] << 8);
    minVer = (version & 0x0007);
    majVer = ((version >> 3) & 0x1FFF);
    printf("FPGA currently running: %s (v%u.%u)\n", verBuffer[0] ? "bootloader" : "payload", majVer, minVer);

    i2c_writeBuffer(FPGA_ADDR, CMD_BOOTBL, unlockBuffer, 8, &error);
    usleep(50000);

    // Confirm FPGA entered flash/bootloader mode (verBuffer[0] == 1)
    i2c_readBuffer(FPGA_ADDR, CMD_GETVER, &error, verBuffer, 3);
    if (error || verBuffer[0] != 1) {
        printf("FPGA failed to enter flash mode (err=%u, mode=%u)\n", error, verBuffer[0]);
        fclose(fp);
        LWP_MutexLock(updateMutex);
        updateSuccess = false;
        updating = false;
        LWP_MutexUnlock(updateMutex);
        return NULL;
    }

    // 4. Stream all 256-byte blocks with verified I2C error & status checks
    u32 tempSize = size;
    u32 flashedSize = 0;
    u32 address = FPGA_PAYLOAD_ADDR;

    while (tempSize) {
        u8 retries = FLASH_RETRIES;
        bool flashed = false;

        tempBuffer[0] = address & 0xFF;
        tempBuffer[1] = (address >> 8) & 0xFF;
        tempBuffer[2] = (address >> 16) & 0xFF;

        if (fread(&tempBuffer[3], 1, FPGA_BLOCK_SIZE + 2, fp) != (FPGA_BLOCK_SIZE + 2)) {
            printf("FPGA update failed: file read error at 0x%06X\n", address);
            fclose(fp);
            LWP_MutexLock(updateMutex);
            updateSuccess = false;
            updating = false;
            LWP_MutexUnlock(updateMutex);
            return NULL;
        }

        while (retries-- && !flashed) {
            writeFlashError = ERR_WRONGCRC; // reset before each transfer
            i2c_writeReadBuffer(FPGA_ADDR, CMD_WRITEFLASH, tempBuffer, 5 + FPGA_BLOCK_SIZE, &writeFlashError, 1, &error);

            if (!error && writeFlashError == ERR_NONE) {
                flashed = true;
            } else {
                printf("FPGA %06X: i2cErr=%d flashErr=%d\n", address, error, writeFlashError);
                usleep(10000); // 10 ms backoff for SPI sector erase / page program
            }
        }

        if (!flashed) {
            fclose(fp);
            LWP_MutexLock(updateMutex);
            updateSuccess = false;
            updating = false;
            LWP_MutexUnlock(updateMutex);
            return NULL;
        }

        flashedSize += FPGA_BLOCK_SIZE + 2;
        tempSize -= FPGA_BLOCK_SIZE + 2;
        address += FPGA_BLOCK_SIZE;

        LWP_MutexLock(updateMutex);
        updateProgress = 100 * flashedSize / size;
        LWP_MutexUnlock(updateMutex);
    }
    fclose(fp);

    // 5. Boot new FPGA bitstream and poll until payload responds (up to 2 seconds)
    printf("FPGA booting payload\n");
    i2c_writeBuffer(FPGA_ADDR, CMD_BOOTPAYLOAD, unlockBuffer, 8, &error);

    bool payloadReady = false;
    for (int i = 0; i < 40; i++) {
        usleep(50000); // 50 ms * 40 = 2.0 s max for ECP5 SPI reconfiguration
        i2c_readBuffer(FPGA_ADDR, CMD_GETVER, &error, verBuffer, 3);
        if (!error && verBuffer[0] == 0) {
            payloadReady = true;
            break;
        }
    }

    LWP_MutexLock(updateMutex);
    updating = false;
    updateSuccess = payloadReady;
    LWP_MutexUnlock(updateMutex);
    return NULL;
}

//Faster I2C, only during the FPGA update
static void* fpgaUpdateFast(void* arg) {
    u64 start = gettime();
    i2c_setDelay(I2C_DELAY_UPDATE);
    fpgaUpdateThread(arg);
    i2c_setDelay(I2C_DELAY_NORMAL);
    printf("FPGA update took %u ms\n", (u32)diff_msec(start, gettime()));
    return NULL;
}

void startUpdate(std::string path) {
    if (!updateMutex)
        LWP_MutexInit(&updateMutex, false);
    LWP_MutexLock(updateMutex);
    if (updating) {
        LWP_MutexUnlock(updateMutex);
        return;
    }
    updating = true;
    updateSuccess = false;
    updatePath = path;
    updateProgress = 0;
    LWP_MutexUnlock(updateMutex);

    if (updateThreadStack == NULL)
        updateThreadStack = (u8 *)memalign(32, STACKSIZE);

    printf("Starting FPGA update thread\n");
    LWP_CreateThread(&updateThreadHandle, fpgaUpdateFast, NULL, updateThreadStack, STACKSIZE, 30);
}

float getVer() {
    u8 error;
    u8 verBuffer[3] = {0, 0, 0};
    i2c_readBuffer(FPGA_ADDR, CMD_GETVER, &error, verBuffer, 3);
    u16 version = verBuffer[1] | (verBuffer[2] << 8);
    return ((version >> 3) & 0x1FFF) + (version & 0x0007) / 10.0f;
}

};

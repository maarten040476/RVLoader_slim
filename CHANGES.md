# PICSLIM and FPGASLIM changes

This adds support for a custom PIC (**PICSLIM**) and FPGA (**FPGASLIM**) to RVLoader.
PMS2 and PMS2 Lite keep using the original code.

## Devices

| Device    | I2C address | Update file on drive | File header |
|-----------|-------------|----------------------|-------------|
| PMS2      | 0x20        | `/pms2.bin`          | `PMS2 4LT`  |
| PMS2 Lite | 0x21        | `/pms2_lite.bin`     | `PMS2L4LT`  |
| PICSLIM   | 0x22        | `/picslim.bin`       | `PIC_SLIM`  |
| FPGASLIM  | 0x23        | `/fpga.bin`          | `SLIMFPGA`  |

## What is different in RVLoader

**Detection**
- When a PIC answers at 0x22, the menus use PICSLIM instead of PMS2.
- The FPGA is detected separately at 0x23.
- The Status menu shows **PICSLIM detected** and **FPGASLIM detected**.

**Power menu**
- PICSLIM shows all options, whatever version it reports.
- PICSLIM hides power button type, power button polarity and status LED type. Their stored values are not changed. To show one again, remove it from `PICSLIM_HIDDEN` in `powerSettings.lua`.
- PICSLIM's update entry is called **PIC firmware update**.
- **FPGA firmware update** and the FPGA version appear when the FPGA is detected.

**Updates**
- The I2C delay is 4 us during PICSLIM and FPGA updates, and 10 us otherwise.
- PIC polling stops while the FPGA is updating.
- The PIC update has extra checks for file size, read errors and I2C errors.
- The FPGA update writes 256-byte blocks starting at flash address `0x200000`.

**Temperature**
- PICSLIM uses an NTC B value of 3380. PMS2 keeps 3988.

## Files

All paths are from the project root.

**New**
- `main/source/peripherals/picslim.cpp`: PIC driver and update
- `main/include/peripherals/picslim.h`
- `main/source/peripherals/fpgaslim.cpp`: FPGA detection, version and update
- `main/include/peripherals/fpgaslim.h`
- `main/source/luasupport/luapicslimlib.cpp`: menu functions for both

**Changed**
- `main/source/main.cpp`: detects PICSLIM at start
- `main/source/luasupport.cpp`, `main/include/luasupport.h`: load the new menu functions
- `main/source/i2c.c`, `main/include/i2c.h`: add `i2c_setDelay()`
- `driveRoot/rvloader/themes/main/scripts/powerSettings.lua`: Power menu changes
- `driveRoot/rvloader/themes/main/scripts/systemStatus.lua`: Status menu changes

**Same as the original**
- `pms2.cpp`, `pms2.h`, `luapms2lib.cpp`

## PIC project (separate from RVLoader)

- I2C client address is 0x22 (`I2C1ADR0` and `I2C1ADR2` are `0x44`). A bootloader with its own I2C setup needs the same address.
- In `tools/make_pms2_bin.py`: `MAGIC = b"PIC_SLIM"`
- MPLAB X, post-build line:

```
python tools/make_pms2_bin.py ${ImagePath} dist/picslim.bin
```

## Install

1. Build with `make`, or push to GitHub and download **SD Card Files** from **Actions**.
2. Copy the build and the Lua scripts to the drive.
3. Put `picslim.bin` and `fpga.bin` in the top folder of the drive.

## Testing

PMS2 and PMS2 Lite have not been tested on real hardware with these changes.
A simulated Power menu test, with no FPGA present, showed the same entries for both as the original script.

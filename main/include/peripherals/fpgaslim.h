#pragma once

#include <string>
#include <gccore.h>

namespace FPGASLIM {
    bool isConnected();
    float getVer();
    void startUpdate(std::string path);
    bool isUpdating();
    u32 getUpdateProgress();
    bool hasUpdateSucceeded();
};

#pragma once

enum WiFiMode {
    WIFI_STOCK = 0, //Stock WD and WL: the module is required
    WIFI_REMOVE,    //RVLoader NoWiFi: no WL, custom WD
    WIFI_AUTO,      //Patched stock WD and WL: works with or without the module
};

void loadIOSModules();
void installIOS(u8 slot, u8 newSlot, bool patches, WiFiMode wifi);
bool loadHomebrewChannelWAD();
bool fixHomebrewChannel();

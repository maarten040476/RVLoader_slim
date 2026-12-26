#include <libgui.h>
#include <gccore.h>
#include <lua.hpp>
#include "main.h"
#include "luasupport.h"
#include "picslim.h"
#include "fpgaslim.h"

static int lua_PICSLIM_isLite(lua_State* L) {
    int argc = lua_gettop(L);
    if (argc != 0) {
        return luaL_error(L, "wrong number of arguments");
    }

    lua_pushboolean(L, PICSLIM::isLite());

    return 1;
}

static int lua_PICSLIM_getUpdateProgress(lua_State* L) {
    int argc = lua_gettop(L);
    if (argc != 0) {
        return luaL_error(L, "wrong number of arguments");
    }

    lua_pushinteger(L, PICSLIM::getUpdateProgress());

    return 1;
}

static int lua_PICSLIM_isUpdating(lua_State* L) {
    int argc = lua_gettop(L);
    if (argc != 0) {
        return luaL_error(L, "wrong number of arguments");
    }

    lua_pushboolean(L, PICSLIM::isUpdating());

    return 1;
}

static int lua_PICSLIM_hasUpdateSucceeded(lua_State* L) {
    int argc = lua_gettop(L);
    if (argc != 0) {
        return luaL_error(L, "wrong number of arguments");
    }

    lua_pushboolean(L, PICSLIM::hasUpdateSucceeded());

    return 1;
}

static int lua_PICSLIM_startUpdate(lua_State* L) {
    int argc = lua_gettop(L);
    if (argc != 1) {
        return luaL_error(L, "wrong number of arguments");
    }

    PICSLIM::startUpdate(luaL_checkstring(L, 1));

    return 0;
}


static int lua_PICSLIM_isConnected(lua_State* L) {
    int argc = lua_gettop(L);
    if (argc != 0) {
        return luaL_error(L, "wrong number of arguments");
    }

    lua_pushboolean(L, PICSLIM::isConnected());

    return 1;
}


static int lua_PICSLIM_getVer(lua_State* L) {
    int argc = lua_gettop(L);
    if (argc != 0) {
        return luaL_error(L, "wrong number of arguments");
    }

    lua_pushnumber(L, PICSLIM::getVer());

    return 1;
}

static int lua_PICSLIM_getConf0(lua_State* L) {
    int argc = lua_gettop(L);
    if (argc != 0) {
        return luaL_error(L, "wrong number of arguments");
    }

    lua_pushinteger(L, PICSLIM::getConf0());

    return 1;
}

static int lua_PICSLIM_getPot(lua_State* L) {
    int argc = lua_gettop(L);
    if (argc != 0) {
        return luaL_error(L, "wrong number of arguments");
    }

    lua_pushinteger(L, PICSLIM::getPot());

    return 1;
}

static int lua_PICSLIM_getChargeCurrent(lua_State* L) {
    int argc = lua_gettop(L);
    if (argc != 0) {
        return luaL_error(L, "wrong number of arguments");
    }

    lua_pushinteger(L, PICSLIM::getChargeCurrent());

    return 1;
}

static int lua_PICSLIM_getTermCurrent(lua_State* L) {
    int argc = lua_gettop(L);
    if (argc != 0) {
        return luaL_error(L, "wrong number of arguments");
    }

    lua_pushinteger(L, PICSLIM::getTermCurrent());

    return 1;
}

static int lua_PICSLIM_getPreChargeCurrent(lua_State* L) {
    int argc = lua_gettop(L);
    if (argc != 0) {
        return luaL_error(L, "wrong number of arguments");
    }

    lua_pushinteger(L, PICSLIM::getPreChargeCurrent());

    return 1;
}

static int lua_PICSLIM_getChargeVoltage(lua_State* L) {
    int argc = lua_gettop(L);
    if (argc != 0) {
        return luaL_error(L, "wrong number of arguments");
    }

    lua_pushinteger(L, PICSLIM::getChargeVoltage());

    return 1;
}

static int lua_PICSLIM_getTREG(lua_State* L) {
    int argc = lua_gettop(L);
    if (argc != 0) {
        return luaL_error(L, "wrong number of arguments");
    }

    lua_pushinteger(L, PICSLIM::getTREG());

    return 1;
}

static int lua_PICSLIM_getChargeStatus(lua_State* L) {
    int argc = lua_gettop(L);
    if (argc != 0) {
        return luaL_error(L, "wrong number of arguments");
    }

    lua_pushinteger(L, PICSLIM::getChargeStatus());

    return 1;
}

static int lua_PICSLIM_getBatDesignCapacity(lua_State* L) {
    int argc = lua_gettop(L);
    if (argc != 0) {
        return luaL_error(L, "wrong number of arguments");
    }

    lua_pushinteger(L, PICSLIM::getBatDesignCapacity());

    return 1;
}

static int lua_PICSLIM_getSOC(lua_State* L) {
    int argc = lua_gettop(L);
    if (argc != 0) {
        return luaL_error(L, "wrong number of arguments");
    }

    lua_pushnumber(L, PICSLIM::getSOC());

    return 1;
}

static int lua_PICSLIM_getSOCRaw(lua_State* L) {
    int argc = lua_gettop(L);
    if (argc != 0) {
        return luaL_error(L, "wrong number of arguments");
    }

    lua_pushinteger(L, PICSLIM::getSOCRaw());

    return 1;
}

static int lua_PICSLIM_getVCell(lua_State* L) {
    int argc = lua_gettop(L);
    if (argc != 0) {
        return luaL_error(L, "wrong number of arguments");
    }

    lua_pushnumber(L, PICSLIM::getVCell());

    return 1;
}

static int lua_PICSLIM_getVCellRaw(lua_State* L) {
    int argc = lua_gettop(L);
    if (argc != 0) {
        return luaL_error(L, "wrong number of arguments");
    }

    lua_pushinteger(L, PICSLIM::getVCellRaw());

    return 1;
}

static int lua_PICSLIM_getCurrent(lua_State* L) {
    int argc = lua_gettop(L);
    if (argc != 0) {
        return luaL_error(L, "wrong number of arguments");
    }

    lua_pushnumber(L, PICSLIM::getCurrent());

    return 1;
}

static int lua_PICSLIM_getCurrentRaw(lua_State* L) {
    int argc = lua_gettop(L);
    if (argc != 0) {
        return luaL_error(L, "wrong number of arguments");
    }

    lua_pushinteger(L, PICSLIM::getCurrentRaw());

    return 1;
}

static int lua_PICSLIM_getTTE(lua_State* L) {
    int argc = lua_gettop(L);
    if (argc != 0) {
        return luaL_error(L, "wrong number of arguments");
    }

    lua_pushinteger(L, PICSLIM::getTTE());

    return 1;
}

static int lua_PICSLIM_getTTF(lua_State* L) {
    int argc = lua_gettop(L);
    if (argc != 0) {
        return luaL_error(L, "wrong number of arguments");
    }

    lua_pushinteger(L, PICSLIM::getTTF());

    return 1;
}

static int lua_PICSLIM_setConf0(lua_State* L) {
    int argc = lua_gettop(L);
    if (argc != 1) {
        return luaL_error(L, "wrong number of arguments");
    }

    PICSLIM::setConf0(luaL_checkinteger(L, 1));

    return 0;
}

static int lua_PICSLIM_setChargeCurrent(lua_State* L) {
    int argc = lua_gettop(L);
    if (argc != 1) {
        return luaL_error(L, "wrong number of arguments");
    }

    PICSLIM::setChargeCurrent(luaL_checkinteger(L, 1));

    return 0;
}

static int lua_PICSLIM_setTermCurrent(lua_State* L) {
    int argc = lua_gettop(L);
    if (argc != 1) {
        return luaL_error(L, "wrong number of arguments");
    }

    PICSLIM::setTermCurrent(luaL_checkinteger(L, 1));

    return 0;
}

static int lua_PICSLIM_setPreChargeCurrent(lua_State* L) {
    int argc = lua_gettop(L);
    if (argc != 1) {
        return luaL_error(L, "wrong number of arguments");
    }

    PICSLIM::setPreChargeCurrent(luaL_checkinteger(L, 1));

    return 0;
}

static int lua_PICSLIM_setChargeVoltage(lua_State* L) {
    int argc = lua_gettop(L);
    if (argc != 1) {
        return luaL_error(L, "wrong number of arguments");
    }

    PICSLIM::setChargeVoltage(luaL_checkinteger(L, 1));

    return 0;
}

static int lua_PICSLIM_setTREG(lua_State* L) {
    int argc = lua_gettop(L);
    if (argc != 1) {
        return luaL_error(L, "wrong number of arguments");
    }

    PICSLIM::setTREG(luaL_checkinteger(L, 1));

    return 0;
}

static int lua_PICSLIM_setBatDesignCapacity(lua_State* L) {
    int argc = lua_gettop(L);
    if (argc != 1) {
        return luaL_error(L, "wrong number of arguments");
    }

    PICSLIM::setBatDesignCapacity(luaL_checkinteger(L, 1));

    return 0;
}

static int lua_PICSLIM_enableShippingMode(lua_State* L) {
    int argc = lua_gettop(L);
    if (argc != 0) {
        return luaL_error(L, "wrong number of arguments");
    }

    PICSLIM::enableShippingMode();

    return 0;
}

static int lua_PICSLIM_flashConfig(lua_State* L) {
    int argc = lua_gettop(L);
    if (argc != 0) {
        return luaL_error(L, "wrong number of arguments");
    }

    PICSLIM::flashConfig();

    return 0;
}

static int lua_PICSLIM_reconfigureMAX(lua_State* L) {
    int argc = lua_gettop(L);
    if (argc != 0) {
        return luaL_error(L, "wrong number of arguments");
    }

    PICSLIM::reconfigureMAX();

    return 0;
}

static int lua_PICSLIM_getNTC(lua_State* L) {
    int argc = lua_gettop(L);
    if (argc != 0) {
        return luaL_error(L, "wrong number of arguments");
    }

    lua_pushnumber(L, PICSLIM::getNTC());

    return 1;
}

static int lua_PICSLIM_getFanSpeed(lua_State* L) {
    int argc = lua_gettop(L);
    if (argc != 0) {
        return luaL_error(L, "wrong number of arguments");
    }

    lua_pushinteger(L, PICSLIM::getFanSpeed());

    return 1;
}

static int lua_PICSLIM_setFanSpeed(lua_State* L) {
    int argc = lua_gettop(L);
    if (argc != 1) {
        return luaL_error(L, "wrong number of arguments");
    }

    PICSLIM::setFanSpeed(luaL_checkinteger(L, 1));

    return 0;
}

static int lua_PICSLIM_freeFan(lua_State* L) {
    int argc = lua_gettop(L);
    if (argc != 0) {
        return luaL_error(L, "wrong number of arguments");
    }

    PICSLIM::freeFan();

    return 0;
}

static int lua_PICSLIM_getFanPIDkP(lua_State* L) {
    int argc = lua_gettop(L);
    if (argc != 0) {
        return luaL_error(L, "wrong number of arguments");
    }

    lua_pushnumber(L, PICSLIM::getFanPIDkP());

    return 1;
}

static int lua_PICSLIM_setFanPIDkP(lua_State* L) {
    int argc = lua_gettop(L);
    if (argc != 1) {
        return luaL_error(L, "wrong number of arguments");
    }

    PICSLIM::setFanPIDkP(luaL_checknumber(L, 1));

    return 0;
}

static int lua_PICSLIM_getFanPIDkI(lua_State* L) {
    int argc = lua_gettop(L);
    if (argc != 0) {
        return luaL_error(L, "wrong number of arguments");
    }

    lua_pushnumber(L, PICSLIM::getFanPIDkI());

    return 1;
}

static int lua_PICSLIM_setFanPIDkI(lua_State* L) {
    int argc = lua_gettop(L);
    if (argc != 1) {
        return luaL_error(L, "wrong number of arguments");
    }

    PICSLIM::setFanPIDkI(luaL_checknumber(L, 1));

    return 0;
}

static int lua_PICSLIM_getFanPIDkD(lua_State* L) {
    int argc = lua_gettop(L);
    if (argc != 0) {
        return luaL_error(L, "wrong number of arguments");
    }

    lua_pushnumber(L, PICSLIM::getFanPIDkD());

    return 1;
}

static int lua_PICSLIM_setFanPIDkD(lua_State* L) {
    int argc = lua_gettop(L);
    if (argc != 1) {
        return luaL_error(L, "wrong number of arguments");
    }

    PICSLIM::setFanPIDkD(luaL_checknumber(L, 1));

    return 0;
}

static int lua_PICSLIM_getFanPIDTarget(lua_State* L) {
    int argc = lua_gettop(L);
    if (argc != 0) {
        return luaL_error(L, "wrong number of arguments");
    }

    lua_pushnumber(L, PICSLIM::getFanPIDTarget());

    return 1;
}

static int lua_PICSLIM_setFanPIDTarget(lua_State* L) {
    int argc = lua_gettop(L);
    if (argc != 1) {
        return luaL_error(L, "wrong number of arguments");
    }

    PICSLIM::setFanPIDTarget(luaL_checknumber(L, 1));

    return 0;
}

static int lua_PICSLIM_getFanRange(lua_State* L) {
    int argc = lua_gettop(L);
    if (argc != 0) {
        return luaL_error(L, "wrong number of arguments");
    }

    PICSLIM::fanRange_t range = PICSLIM::getFanRange();

    lua_newtable(L);
    luaSetTableIntField(L, "min", range.min);
    luaSetTableIntField(L, "max", range.max);

    return 1;
}

static int lua_PICSLIM_setFanRange(lua_State* L) {
    PICSLIM::fanRange_t range;
    int argc = lua_gettop(L);
    if (argc != 1) {
        return luaL_error(L, "wrong number of arguments");
    }

    luaL_checktype(L, 1, LUA_TTABLE);
    //Grab fields
    lua_getfield(L, 1, "min");
    lua_getfield(L, 1, "max");

    range.min = luaL_checkinteger(L, -2);
    range.max = luaL_checkinteger(L, -1);

    lua_pop(L, 3); //Pop table and range data

    PICSLIM::setFanRange(range);

    return 0;
}

static int lua_PICSLIM_getLEDIntensity(lua_State* L) {
    int argc = lua_gettop(L);
    if (argc != 0) {
        return luaL_error(L, "wrong number of arguments");
    }

    lua_pushinteger(L, PICSLIM::getLEDIntensity());

    return 1;
}

static int lua_PICSLIM_setLEDIntensity(lua_State* L) {
    int argc = lua_gettop(L);
    if (argc != 1) {
        return luaL_error(L, "wrong number of arguments");
    }

    PICSLIM::setLEDIntensity(luaL_checkinteger(L, 1));

    return 0;
}

static const luaL_Reg PICSLIM_functions[] = {
    {"isLite", lua_PICSLIM_isLite},
    {"getUpdateProgress", lua_PICSLIM_getUpdateProgress},
    {"isUpdating", lua_PICSLIM_isUpdating},
    {"startUpdate", lua_PICSLIM_startUpdate},
    {"isConnected", lua_PICSLIM_isConnected},
    {"hasUpdateSucceeded", lua_PICSLIM_hasUpdateSucceeded},
    {"getVer", lua_PICSLIM_getVer},
    {"getConf0", lua_PICSLIM_getConf0},
    {"getPot", lua_PICSLIM_getPot},
    {"getChargeCurrent", lua_PICSLIM_getChargeCurrent},
    {"getTermCurrent", lua_PICSLIM_getTermCurrent},
    {"getPreChargeCurrent", lua_PICSLIM_getPreChargeCurrent},
    {"getChargeVoltage", lua_PICSLIM_getChargeVoltage},
    {"getTREG", lua_PICSLIM_getTREG},
    {"getChargeStatus", lua_PICSLIM_getChargeStatus},
    {"getBatDesignCapacity", lua_PICSLIM_getBatDesignCapacity},
    {"getSOC", lua_PICSLIM_getSOC},
    {"getSOCRaw", lua_PICSLIM_getSOCRaw},
    {"getVCell", lua_PICSLIM_getVCell},
    {"getVCellRaw", lua_PICSLIM_getVCellRaw},
    {"getCurrent", lua_PICSLIM_getCurrent},
    {"getCurrentRaw", lua_PICSLIM_getCurrentRaw},
    {"getTTE", lua_PICSLIM_getTTE},
    {"getTTF", lua_PICSLIM_getTTF},
    {"setConf0", lua_PICSLIM_setConf0},
    {"setChargeCurrent", lua_PICSLIM_setChargeCurrent},
    {"setTermCurrent", lua_PICSLIM_setTermCurrent},
    {"setPreChargeCurrent", lua_PICSLIM_setPreChargeCurrent},
    {"setChargeVoltage", lua_PICSLIM_setChargeVoltage},
    {"setTREG", lua_PICSLIM_setTREG},
    {"setBatDesignCapacity", lua_PICSLIM_setBatDesignCapacity},
    {"enableShippingMode", lua_PICSLIM_enableShippingMode},
    {"flashConfig", lua_PICSLIM_flashConfig},
    {"reconfigureMAX", lua_PICSLIM_reconfigureMAX},
    {"getNTC", lua_PICSLIM_getNTC},
    {"getFanSpeed", lua_PICSLIM_getFanSpeed},
    {"setFanSpeed", lua_PICSLIM_setFanSpeed},
    {"freeFan", lua_PICSLIM_freeFan},
    {"getFanPIDkP", lua_PICSLIM_getFanPIDkP},
    {"setFanPIDkP", lua_PICSLIM_setFanPIDkP},
    {"getFanPIDkI", lua_PICSLIM_getFanPIDkI},
    {"setFanPIDkI", lua_PICSLIM_setFanPIDkI},
    {"getFanPIDkD", lua_PICSLIM_getFanPIDkD},
    {"setFanPIDkD", lua_PICSLIM_setFanPIDkD},
    {"getFanPIDTarget", lua_PICSLIM_getFanPIDTarget},
    {"setFanPIDTarget", lua_PICSLIM_setFanPIDTarget},
    {"getFanRange", lua_PICSLIM_getFanRange},
    {"setFanRange", lua_PICSLIM_setFanRange},
    {"getLEDIntensity", lua_PICSLIM_getLEDIntensity},
    {"setLEDIntensity", lua_PICSLIM_setLEDIntensity},
    {NULL, NULL}
};

static int lua_FPGASLIM_isConnected(lua_State* L) {
    lua_pushboolean(L, FPGASLIM::isConnected());
    return 1;
}
static int lua_FPGASLIM_getVer(lua_State* L) {
    lua_pushnumber(L, FPGASLIM::getVer());
    return 1;
}
static int lua_FPGASLIM_startUpdate(lua_State* L) {
    FPGASLIM::startUpdate(luaL_checkstring(L, 1));
    return 0;
}
static int lua_FPGASLIM_isUpdating(lua_State* L) {
    lua_pushboolean(L, FPGASLIM::isUpdating());
    return 1;
}
static int lua_FPGASLIM_getUpdateProgress(lua_State* L) {
    lua_pushinteger(L, FPGASLIM::getUpdateProgress());
    return 1;
}
static int lua_FPGASLIM_hasUpdateSucceeded(lua_State* L) {
    lua_pushboolean(L, FPGASLIM::hasUpdateSucceeded());
    return 1;
}

static const luaL_Reg FPGASLIM_functions[] = {
    {"isConnected", lua_FPGASLIM_isConnected},
    {"getVer", lua_FPGASLIM_getVer},
    {"startUpdate", lua_FPGASLIM_startUpdate},
    {"isUpdating", lua_FPGASLIM_isUpdating},
    {"getUpdateProgress", lua_FPGASLIM_getUpdateProgress},
    {"hasUpdateSucceeded", lua_FPGASLIM_hasUpdateSucceeded},
    {NULL, NULL}
};

void luaRegisterPICSLIMLib(lua_State* L) {
    lua_newtable(L);
    luaL_setfuncs(L, FPGASLIM_functions, 0);
    lua_setglobal(L, "FPGASLIM");

    //No PICSLIM: leave the original PMS2 table alone
    if (!PICSLIM::isConnected())
        return;

    lua_newtable(L);
    luaL_setfuncs(L, PICSLIM_functions, 0);
    luaSetTableIntField(L, "PWR_BTN_MOMEN", 0x00);
    luaSetTableIntField(L, "PWR_BTN_TOGGLE", 0x01);
    luaSetTableIntField(L, "PWR_BTN_TYPE", 0x01);
    luaSetTableIntField(L, "PWR_BTN_ACTLOW", 0x00);
    luaSetTableIntField(L, "PWR_BTN_ACTHI", 0x02);
    luaSetTableIntField(L, "PWR_BTN_POLARITY", 0x02);
    luaSetTableIntField(L, "STAT_LED_STD", 0x00);
    luaSetTableIntField(L, "STAT_LED_WSD", 0x04);
    luaSetTableIntField(L, "STAT_LED_WSB", 0x08);
    luaSetTableIntField(L, "STAT_LED_TYPE", 0x0C);
    luaSetTableIntField(L, "CHG_STAT_NOT_CHG", CHG_STAT_NOT_CHG);
    luaSetTableIntField(L, "CHG_STAT_PRE_CHG", CHG_STAT_PRE_CHG);
    luaSetTableIntField(L, "CHG_STAT_FAST_CHG", CHG_STAT_FAST_CHG);
    luaSetTableIntField(L, "CHG_STAT_DONE", CHG_STAT_DONE);
    lua_pushstring(L, "PICSLIM");
    lua_setfield(L, -2, "NAME");
    lua_pushstring(L, "/picslim.bin");
    lua_setfield(L, -2, "UPDATE_FILE");
    //Replaces PMS2, so every existing menu uses your PIC
    lua_setglobal(L, "PMS2");
}

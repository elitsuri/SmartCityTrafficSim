// File: GlobalConfig.cpp
#include "GlobalConfig.h"

GlobalConfig& GlobalConfig::getInstance() {
    static GlobalConfig instance;
    return instance;
}

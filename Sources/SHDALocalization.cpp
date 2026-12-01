//
//  SHDALocalization.cpp
//  SimpleHDA
//
//  Created by laobamac on 2026/8/28.
//  Copyright © 2026 laobamac. All rights reserved.
//
#include "SHDALocalization.hpp"
#include <IOKit/IORegistryEntry.h>
#include <libkern/libkern.h>
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-W#warnings"
#pragma clang diagnostic ignored "-Winconsistent-missing-override"
#include <IOKit/audio/IOAudioDevice.h>
#pragma clang diagnostic pop

namespace {
using DeviceSetter = void (*)(IOAudioDevice *, const char *);
DeviceSetter nativeDeviceName;
DeviceSetter nativeShortName;

void setDeviceName(IOAudioDevice *device, const char *name) {
    device->IORegistryEntry::setProperty(shda::localizedBundleProperty, shda::localizedBundlePath);
    nativeDeviceName(device, name && !strcmp(name, "DeviceN") ? "DeviceName" : name);
}

void setShortName(IOAudioDevice *device, const char *name) {
    device->IORegistryEntry::setProperty(shda::localizedBundleProperty, shda::localizedBundlePath);
    nativeShortName(device, name && !strcmp(name, "DeviceS") ? "DeviceShortName" : name);
}

bool bind(const char *name, const char *symbol, uint64_t &address, DeviceSetter &native, DeviceSetter wrapper) {
    if (strcmp(name, symbol) || !address || native) return false;
    native = reinterpret_cast<DeviceSetter>(address);
    address = reinterpret_cast<uintptr_t>(wrapper);
    return true;
}
}

bool shda::bindLocalizationSymbol(const char *name, uint64_t &address) {
    return bind(name, "__ZN13IOAudioDevice13setDeviceNameEPKc", address, nativeDeviceName, setDeviceName) ||
        bind(name, "__ZN13IOAudioDevice18setDeviceShortNameEPKc", address, nativeShortName, setShortName);
}

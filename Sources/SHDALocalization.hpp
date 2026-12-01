//
//  SHDALocalization.hpp
//  SimpleHDA
//
//  Created by laobamac on 2026/8/28.
//  Copyright © 2026 laobamac. All rights reserved.
//
#ifndef SHDA_LOCALIZATION_HPP
#define SHDA_LOCALIZATION_HPP

#include <stdint.h>

namespace shda {
inline constexpr char localizedBundleProperty[] = "IOAudioDeviceLocalizedBundle";
inline constexpr char localizedBundlePath[] =
    "../../../Library/Audio/Plug-Ins/SimpleHDA/SimpleHDALocalization.bundle";
inline constexpr unsigned localizationImportCount = 2;

bool bindLocalizationSymbol(const char *, uint64_t &);
}

#endif

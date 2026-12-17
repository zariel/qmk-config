#pragma once

#include "os_detection.h"

enum layers {
    BASE,
    GAME,
    NAV,
    NUM,
    SYM,
    FN,
    SYSTEM,
};

static inline bool apple_host(void) {
    os_variant_t os = detected_host_os();
    return os == OS_MACOS || os == OS_IOS;
}

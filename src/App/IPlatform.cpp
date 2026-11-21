#include "../../include/Eclipse/IPlatform.h"

extern Eclipse::IPlatform* g_platform;

// From src/App/0x00413780_Eclipse_IPlatform_IPlatform.cpp
// FUNCTION: 0x00413780
Eclipse::IPlatform::IPlatform() { g_platform = this; }

// From src/App/0x00413790_Eclipse_IPlatform_IPlatform.cpp
// FUNCTION: 0x00413790
Eclipse::IPlatform::~IPlatform() {
    if (g_platform == this) {
        g_platform = 0;
    }
}

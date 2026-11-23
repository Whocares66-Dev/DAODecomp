#pragma once
#include <windows.h>

#include "TwoDimArrayCache/Entry.h"

class AppearanceCache : public TwoDimArrayCache {
public:
    class AppearanceEntry : public TwoDimArrayCache::Entry {
    public:
        AppearanceEntry();
        virtual void Load();
        char pad0C[0xa8];
    };
    virtual AppearanceEntry* CreateEntry();
};

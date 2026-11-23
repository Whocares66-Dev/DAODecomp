#pragma once
#include <windows.h>

#include "TwoDimArrayCache/Entry.h"

class VisualEffectCache : public TwoDimArrayCache {
public:
    class VisualEffectEntry : public TwoDimArrayCache::Entry {
    public:
        VisualEffectEntry();
        virtual void Load();
        char pad0C[0xb8];
    };
    virtual VisualEffectEntry* CreateEntry();
};

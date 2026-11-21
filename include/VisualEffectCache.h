#pragma once
#include <windows.h>

class TwoDimArrayCache {
public:
    class Entry {
    public:
        virtual ~Entry();
        virtual void Load();
        unsigned int key;
        unsigned int referenceCount;
    };
    virtual Entry* CreateEntry() = 0;
    virtual ~TwoDimArrayCache();
    char pad04[0x34];
};

class VisualEffectCache : public TwoDimArrayCache {
public:
    class VisualEffectEntry : public TwoDimArrayCache::Entry {
    public:
        VisualEffectEntry();
        char pad0C[0xb8];
    };
    virtual VisualEffectEntry* CreateEntry();
};

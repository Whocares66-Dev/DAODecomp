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

class AppearanceCache : public TwoDimArrayCache {
public:
    class AppearanceEntry : public TwoDimArrayCache::Entry {
    public:
        AppearanceEntry();
        char pad0C[0xa8];
    };
    virtual AppearanceEntry* CreateEntry();
};

#pragma once
// slot 0 CreateEntry 0x0074A320; the entries it makes are
// AppearanceCache::AppearanceEntry
#include <windows.h>

#include "TwoDimArrayCache/Entry.h"
#include <xstring>
#include "ECBase/ECString.h"

class AppearanceCache : public TwoDimArrayCache
{
  public:
    class AppearanceEntry : public TwoDimArrayCache::Entry
    {
      public:
        struct Byte0
        {
            unsigned char v;
            Byte0() : v(0)
            {
            }
        };
        struct Int0
        {
            int v;
            Int0() : v(0)
            {
            }
        };
        struct Int100
        {
            int v;
            Int100() : v(100)
            {
            }
        };
        struct Flt2
        {
            float x;
            float y;
            Flt2() : x(0.0f), y(0.0f)
            {
            }
        };

        virtual ~AppearanceEntry(); // slot 0, 0x0074A420
        virtual void Load();
        AppearanceEntry();
        std::wstring s0C;     // +0xC own, 3 files
        std::wstring s28;     // +0x28 own, 3 files
        std::wstring s44;     // +0x44 own, 3 files
        ECBase::ECString s60; // +0x60 (CCCreature::GetSyncTreeName 0x006A51C0
                              // copies it with ECString::operator= 0x004C2AB0)
        std::wstring s7C;     // +0x7C own, 3 files
        Byte0 flag98;         // +0x98 own, 2 files [width from tsv]
        Int0 i9C;             // +0x9C own, 2 files [width from tsv]
        Int0 iA0;             // +0xA0 own, 2 files [width from tsv]
        Int100 iA4;           // +0xA4 own, 2 files [width from tsv]
        Flt2 fA8;             // +0xA8 own, 2 files [width from tsv]
        Int0 iB0;             // +0xB0 own, 2 files [width from tsv]
    };
    virtual AppearanceEntry *CreateEntry();
};

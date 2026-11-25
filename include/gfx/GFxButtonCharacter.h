#ifndef INC_GFXBUTTONCHARACTER_H
#define INC_GFXBUTTONCHARACTER_H

#include "GFxCharacter.h"
#include "GFxButton.h"

// GFxButtonCharacter: RTTI base GFxASCharacter (exe COL 0x00B893BC). Size 0xBC: operator new (push 0xBC) at
// 0x00971E90 before the constructor 0x009700C0. vftables: +0x00 0x00B4DDF4 (75 slots: the 72 of GFxASCharacter plus
// three new ones), +0x10 0x00B4DDE4, +0x6C 0x00B4DD84; the constructor stores all three.
// Members are those the constructor stores (zero-initialised dwords) and uses; the rest stays pad_XXXX.
class GFxButtonCharacter : public GFxASCharacter
{
public:
    GFxButtonCharacterDef* pDef;    // +0x98 constructor argument
    UInt32 pad_009C;                // +0x9C zeroed by the constructor
    UInt8 pad_00A0[12];             // +0xA0 array of 4-byte elements {data, size, capacity}: ctor passes &+0xA0 and
                                    //        pDef->+0x18 (record count) to 0x00951840, then indexes data[i] (4 bytes)
    UInt32 pad_00AC[4];             // +0xAC..+0xBC zeroed by the constructor

    // Slots 72..74 of vftable 0x00B4DDF4 (GFxASCharacter.h declares 72 slots; the exe's GFxASCharacter vftable has 73, so slot 72
    // overrides an undeclared base slot); the library leaves their targets unnamed.
    virtual void vf72();            // slot 72 0x00970420
    virtual void vf73();            // slot 73 0x00970DE0
    virtual void vf74();            // slot 74 0x00971870
};

typedef char GFxButtonCharacter_size[sizeof(GFxButtonCharacter) == 0xBC ? 1 : -1];
typedef char GFxButtonCharacter_pDef[offsetof(GFxButtonCharacter, pDef) == 0x98 ? 1 : -1];
typedef char GFxButtonCharacter_pad_00A0[offsetof(GFxButtonCharacter, pad_00A0) == 0xA0 ? 1 : -1];

#endif

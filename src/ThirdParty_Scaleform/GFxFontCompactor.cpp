#include "GFxFontCompactor.h"

// Pushes the (a,b) key unless it is already on top of the stack, and bumps the
// top entry's refcount.

// From src/ThirdParty_Scaleform/0x009D8730_FUN_009D8730.cpp

// FUNCTION: 0x009D8730
GFxFontCompactor::GFxFontCompactor(unsigned int value)
{
    unk10.SetDword_0x0(value);
    unk14.SetDword_0x0(value);
    unk18 = 0;
    unk1C = 0;
    unk20 = 0;
    unk24 = 0;
    unk28 = 0;
    unk2C = 0;
    unk30 = 64;
    unk34 = 0;
    unk38 = 0;
    unk3C = 0;
    unk40 = 0;
    unk44 = 64;
    unk48 = 0;
    unk4C = 0;
    unk50 = 0;
    unk54 = 0;
    unk58 = 64;
    unk5C = 0;
    unk60 = 0;
    unk64 = 0;
    unk68 = 0;
    unk6C = 0;
    unk70 = 64;
    unk74 = 0;
    unk78 = 0;
    unk7C = 0;
    unk80 = 0;
    unk84 = 64;
}

struct CompactorArray
{
    void FUN_009D0C90();
};
struct CompactorHash
{
    void FUN_0099E960();
};
struct CompactorTable
{
    void FUN_009D78F0();
};

// The body is 0x009D87C0 (called by the deleting destructor 0x009D9AA0): the
// containers, last first.
GFxFontCompactor::~GFxFontCompactor() throw()
{
    ((CompactorArray *)&unk74)->FUN_009D0C90();
    ((CompactorArray *)&unk60)->FUN_009D0C90();
    ((CompactorHash *)&unk5C)->FUN_0099E960();
    ((CompactorArray *)&unk48)->FUN_009D0C90();
    ((CompactorArray *)&unk34)->FUN_009D0C90();
    ((CompactorArray *)&unk20)->FUN_009D0C90();
    ((CompactorTable *)&unk1C)->FUN_009D78F0();
    ((CompactorTable *)&unk18)->FUN_009D78F0();
}

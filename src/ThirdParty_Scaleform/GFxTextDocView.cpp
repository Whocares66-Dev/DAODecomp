#include "../../include/GFxTextDocView.h"


struct EntryIterator {
    EntryArray* array;
    int index;
    __forceinline bool IsFinished() const { return !array || (unsigned)index >= array->size || index < 0; }
    __forceinline void Advance() { if ((unsigned)index < array->size) ++index; }
    __forceinline int* Get() const { return array->data[index]; }
};

namespace GMemory {
void __stdcall Free(void*);
}


struct State;

void __fastcall FUN_00991070(State*);

void __fastcall FUN_00993B80(char*);



// From src/ThirdParty_Scaleform/0x00990AC0_FUN_00990AC0.cpp
// FUNCTION: 0x00990AC0
void GFxTextDocView::vfunction2(unsigned flags)
{
    if ((flags & 0x100) != 0)
        unk14E |= 2;
    else
        unk14E |= 1;
}

// From src/ThirdParty_Scaleform/0x009910E0_FUN_009910E0.cpp
// FUNCTION: 0x009910E0
void GFxTextDocView::FUN_009910E0(int* arg) {
    EntryIterator it = { &unk2C, 0 };
    bool found = false;
    while (!it.IsFinished()) {
        int* entry = it.Get();
        int key = arg[8];
        bool flag = (unsigned)entry[0] >> 31;
        int value = flag ? entry[1] : entry[7];
        if (key == value) {
            found = true;
            if (flag) entry[2] |= 0xffffff;
            else entry[2] = -1;
        } else if (found) break;
        it.Advance();
    }
    unk14E |= 1;
}

// From src/ThirdParty_Scaleform/0x00994400_FUN_00994400.cpp
// FUNCTION: 0x00994400
GFxTextDocView::~GFxTextDocView() throw() {
 FUN_00991070((State*)this);
 Item* item = p20; if (item) { item->FUN_009244B0(0); if (item->data) GMemory::Free(item->data); GMemory::Free(item); }
 char* p = p1c; p20 = 0; if (p) { FUN_00993B80(p); GMemory::Free(p); }
}


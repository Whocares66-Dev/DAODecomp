#pragma once
// OC3Ent::Face::FxArchive: FaceFX's serialization archive (only the members the matched code reads are declared;
// the full size is not shown by the exe from here).
//   +0x4 the mode: 0 and 1 load, 2, 3 and 4 save (FxName serialization 0x00A09630 saves for 2, 3 and 4;
//        FxActor::Serialize 0x00A0AD00 reads its old formats for 0 and 1).
// FUN_00A0F520 (0x00A0F520) serializes a class's name and version and returns the version read (a word; callers
// push the class name string, then 0, 0). FUN_00A0E350 (0x00A0E350) serializes one dword.
#include "OC3Ent/Face/FxObject.h"

namespace OC3Ent {
namespace Face {
class FxName;
class FxArchive {
public:
    unsigned short FUN_00A0F520(const char* className, unsigned int arg1, unsigned short arg2);  // 0x00A0F520
    FxArchive& FUN_00A0E350(unsigned int& value);  // 0x00A0E350

    __forceinline bool IsLoading() const { return mode == 0 || mode == 1; }

    void* unk0;  // +0x0
    int mode;    // +0x4
};

FxArchive& __cdecl operator<<(FxArchive& arc, FxName& name);  // 0x00A09630

// An object serializes itself through its virtual Serialize (FxAnimSet::Serialize 0x00A0B640 calls slot 3 of its
// anim group with the archive the name's operator<< returned).
__forceinline FxArchive& operator<<(FxArchive& arc, FxObject& object)
{
    object.Serialize(arc);
    return arc;
}
}
}

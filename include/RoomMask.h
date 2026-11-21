#pragma once

#include <string.h>

struct Bits4 {
    unsigned int a, b, c, d;
    __forceinline unsigned __int64& operator[](int i) { return ((unsigned __int64*)this)[i]; }

};

class RoomMask {
public:
    bool Intersects(unsigned __int64* other);
    bool IntersectsRoomMask(RoomMask* other);
    static Bits4* __stdcall FromIndex(Bits4* out, int index);
    void SetOwn(int index);
    static Bits4 __stdcall FromIndex(int index);
    Bits4 vis;  // +0x0 own, 3 files [width from tsv]; also: unsigned __int64[2] vis (own, 1 files)
    Bits4 own;  // +0x10 own, 3 files [width from tsv]; also: unsigned __int64[2] own (own, 1 files)
};


#pragma once

#include <string.h>

struct Bits4
{
    unsigned int a, b, c, d;
    __forceinline unsigned __int64 &operator[](int i)
    {
        return ((unsigned __int64 *)this)[i];
    }
};

class RoomMask
{
  public:
    bool Intersects(unsigned __int64 *other);
    bool IntersectsRoomMask(RoomMask *other);
    void SetOwn(int index);
    // 0x0067A440: the mask with only the index's bit set (all clear for -1 or
    // 0x80 and up); a member returning by value (ret 8: the hidden result and the
    // index), its callers pass the mask in ecx (SetOwn 0x0067B8BA,
    // IRoomLayout::BuildVisibilityMasks 0x00A29063 mov ecx,edi); it reads nothing
    // of it
    Bits4 FromIndex(int index);
    Bits4 vis; // +0x0 own, 3 files [width from tsv]; also: unsigned __int64[2]
               // vis (own, 1 files)
    Bits4 own; // +0x10 own, 3 files [width from tsv]; also: unsigned __int64[2]
               // own (own, 1 files)
};

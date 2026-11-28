#include "RoomMask.h"

// From src/World/0x0067A3C0_RoomMask_Intersects.cpp
// FUNCTION: 0x0067A3C0
bool RoomMask::Intersects(unsigned __int64 *other)
{
    int i = 0;
    unsigned __int64 *m = (unsigned __int64 *)&own;
    do
    {
        if (other[i] & *m)
            return true;
        ++m;
        ++i;
    } while (i < 2);
    return false;
}

// From src/World/0x0067A400_RoomMask_IntersectsRoomMask.cpp
// FUNCTION: 0x0067A400
bool RoomMask::IntersectsRoomMask(RoomMask *other)
{
    for (int i = 0; i < 2; ++i)
    {
        if (other->own[i] & own[i])
            return true;
    }
    return false;
}

// From src/World/0x0067A440_RoomMask_FromIndex.cpp
// FUNCTION: 0x0067A440
Bits4 RoomMask::FromIndex(int index)
{
    Bits4 out;
    memset(&out, 0, sizeof(Bits4));
    if (index != -1 && index < 0x80)
    {
        for (int base = 0; base < 0x80; base += 0x40)
        {
            if (index < base + 0x40)
            {
                out[base / 64] = 1ULL << (index - base);
                return out;
            }
        }
    }
    memset(&out, 0, sizeof(Bits4));
    return out;
}

// From src/World/0x0067B890_RoomMask_SetOwn.cpp
// FUNCTION: 0x0067B890
void RoomMask::SetOwn(int index)
{
    memset(this, 0, sizeof(RoomMask));
    vis = FromIndex(index);
    if (index != -1)
    {
        own.a |= vis.a;
        own.b |= vis.b;
        own.c |= vis.c;
        own.d |= vis.d;
    }
}

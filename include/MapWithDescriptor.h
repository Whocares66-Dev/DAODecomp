#pragma once
// MapWithDescriptor: a string-keyed std::map with a LocString describing it. No
// RTTI, no allocation site, and no caller in the exe that would show its total
// size, so only what the constructor (0x00411280, `ret 0x28`: one LocString by
// value) and the destructor (0x00411340) touch is declared:
//   +0x00  empty comparator/allocator slot of the map (never written)
//   +0x04  the map's head node, allocated by the constructor with the map's
//   _Buynode (0x006EB6C0): its three links (+0, +4, +8)
//          point at itself and its flag byte at +0x39 is set to 1 (the
//          red-black tree's nil node)
//   +0x08  the map's element count, set to 0; the destructor erases the whole
//   map (std::map<std::wstring,?>::erase 0x00408040),
//          frees the head node (0x004136C0) and clears +4 and +8
//   +0x0C  not touched by either function
//   +0x10  a LocString (0x28 bytes): the constructor builds it with
//   LocString::LocString (0x004D1BD0) and copies the argument's
//          fields over it (the text through ECString::operator=, 0x004C2AB0);
//          the destructor destroys its text (0x004C0DB0)
// The map's value type is not shown by either function, so the map's 0x10 bytes
// are padding here rather than a typed std::map.
#include <stddef.h>
#include "LocString.h"

class MapWithDescriptor
{
  public:
    MapWithDescriptor(LocString descriptor); // 0x00411280
    ~MapWithDescriptor();                    // 0x00411340

    char pad0[0x10];      // +0x00 the std::map (head at +4, size at +8) and an
                          // untouched dword at +0xC
    LocString descriptor; // +0x10
};
typedef char MapWithDescriptor_off_descriptor[offsetof(MapWithDescriptor, descriptor) == 0x10 ? 1 : -1];

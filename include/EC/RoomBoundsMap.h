#pragma once
// EC::RoomBoundsMap: the room id -> bounds map of an area layout (IAreaLayout
// +0x45C, 0x44 bytes): Map.h's shape (a std::map at +0, a key at +0xC, the
// default value at +0x10), its two members out of line under this name. It
// derives from the std::map itself: its destructor inlines the tree's (a
// Map<int, RoomBounds> base leaves Map's implicit destructor out of line, which
// the exe does not have).
// - The constructor 0x005C9AA0 (ret 0x34: a RoomBounds by value) builds the
// tree's head (_Buynode 0x005C91B0, a
//   0x48-byte node), default-builds the default value inline (zeroed floats at
//   +0x10..+0x24, ECString(L"") at +0x28), leaves the key unwritten, then
//   assigns the argument to the default (floats, ECString::operator=
//   0x004C2AB0) and destroys the argument. IAreaLayout::IAreaLayout passes
//   RoomBounds() (0x005C9E82).
// - The destructor 0x005C9B80: the default's string, then the tree (erase
// 0x005C95C0, the head freed).
// - FindValue is 0x005D0B10 (the address library's
// Core::MapFindValue<int,EC::RoomBounds>).
#include "EC/RoomBounds.h"
#include <map>
namespace EC
{

inline RoomBounds::RoomBounds() : minX(0.0f), minY(0.0f), minZ(0.0f), maxX(0.0f), maxY(0.0f), maxZ(0.0f), name(L"")
{
}

class RoomBoundsMap : public std::map<int, RoomBounds>
{
  public:
    RoomBoundsMap(RoomBounds value);
    ~RoomBoundsMap();
    bool insert(const int &key, const RoomBounds &value); // 0x005D1100
    // find(key)'s value, or the default (ret 4); the library's
    // Core::MapFindValue<int,EC::RoomBounds>
    RoomBounds &MapFindValue(const int &key); // 0x005D0B10
    int key;                                  // +0x0C, not written by the constructor
    RoomBounds defaultValue;                  // +0x10
};
} // namespace EC
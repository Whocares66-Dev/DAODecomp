#pragma once
namespace Gff4 { class Block; }
// Data::StructAccessor: one static function the address library files under
// this name. ReadFieldNameSet 0x0062F0E0 is a cdecl wrapper that calls
// 0x0062ED60 (TlkString::ReadFromStruct: reads a localised string out of a GFF
// struct reader at `offset`) with its own three arguments and returns `dst`; it
// keeps a zeroed volatile local. Nothing in the exe creates a StructAccessor or
// reads a member through one (no `this`), so it declares no data and has no
// size.

class LocString;

namespace Data
{
class StructAccessor
{
  public:
    static LocString __cdecl ReadFieldNameSet(Gff4::Block *accessor,
                                              int offset); // 0x0062F0E0
};
} // namespace Data

#pragma once

namespace ECBase
{
class ECString;
}
namespace Gff4
{
class Block;
}

class StringTable
{
  public:
    static ECBase::ECString __cdecl GetStringAtOffset(const Gff4::Block *block, int offset); // 0x00474240
};

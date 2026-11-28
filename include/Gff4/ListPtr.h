#pragma once
#include <stddef.h>
class Block;
namespace Gff4
{
// What StructReader::GetListPtrById (0x0058B770) fills in: the list's header
// word (its count) and entries, the block holding it and the image size; 12
// bytes (the caller's frame in 0x0058EB90 holds three words).
struct ListPtr
{
    const unsigned int *list; // +0x0
    Block *block;             // +0x4
    unsigned int imageSize;   // +0x8

    __forceinline unsigned Count() const
    {
        return list ? *list : 0;
    }
};
} // namespace Gff4
typedef char Gff4__ListPtr_size[sizeof(Gff4::ListPtr) == 0xC ? 1 : -1];
typedef char Gff4__ListPtr_off_block[offsetof(Gff4::ListPtr, block) == 0x4 ? 1 : -1];

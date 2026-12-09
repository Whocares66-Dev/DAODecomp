#pragma once
#include <stddef.h>
namespace Gff4
{
struct FileHeader;
// What StructReader::GetListPtrById (0x0058B770) fills in: the list's header
// word (its count) and entries, the image holding it and the image size; 12
// bytes (the caller's frame in 0x0058EB90 holds three words).
struct ListPtr
{
    const unsigned int *list; // +0x0
    FileHeader *image;        // +0x4
    unsigned int imageSize;   // +0x8

    unsigned Count() const
    {
        return list ? *list : 0;
    }
};
} // namespace Gff4

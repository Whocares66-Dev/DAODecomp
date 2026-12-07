#pragma once
namespace Gff4
{
// What StructReader::MakeListReader (0x00A485A0) writes: the start of the GFF4 image and the byte offset of a list
// inside it (-1 when the field holds no list). The list is a count word followed by its entries.
struct ListRef
{
    const char *data;    // +0x0
    unsigned int offset; // +0x4

    static const unsigned int *HeaderAt(const char *data, unsigned int offset)
    {
        return (const unsigned int *)(data + offset);
    }
    template <class T> static const T *EntriesAt(const char *data, unsigned int offset)
    {
        return (const T *)(data + offset + 4);
    }
};
} // namespace Gff4

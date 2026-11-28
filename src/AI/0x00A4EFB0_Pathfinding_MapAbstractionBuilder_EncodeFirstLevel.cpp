#include <stddef.h>

extern "C" void __cdecl _invalid_parameter_noinfo();
extern "C" int __cdecl memmove_s(void *dest, size_t destSize, const void *src, size_t count);

namespace std
{
template <class T> struct vector
{
    int hdr;
    T *first;
    T *last;
    T *end;

    unsigned size() const
    {
        return first == 0 ? 0 : (unsigned)(last - first);
    }

    T &operator[](unsigned i)
    {
        if (!(i < size()))
            _invalid_parameter_noinfo();
        return *(i + first);
    }

    void resize(unsigned n, T value);
    void resize(unsigned n)
    {
        resize(n, T());
    }

    struct iterator
    {
        vector *container;
        T *ptr;
    };

    static __forceinline iterator make(vector *container, T *ptr)
    {
        iterator it = {container, ptr};
        return it;
    }

    iterator erase(iterator first, iterator last);
};
} // namespace std

namespace ECBase
{
template <class T> struct ECDynArray
{
    unsigned GetCount();
    int pad0, unk4, unk8;
};

template <> unsigned ECDynArray<unsigned char>::GetCount()
{
    if (unk4 == 0)
        return 0;
    return unk8 - unk4;
}
} // namespace ECBase

namespace Pathfinding
{
struct EdgeRecord
{
    int fromBlock, fromRegion, toBlock, toRegion;
};

struct Entry
{
    unsigned short offset;
    unsigned char count, pad;
};

class MapAbstractionBuilder
{
  public:
    std::vector<int> counts;
    std::vector<std::vector<int> > cellsA;
    std::vector<std::vector<EdgeRecord> > cellsB;
    int blocksX;

    unsigned char EncodeEdgeByte(int *record);
    int FindRegionCentreCell(int block, int label);
    void WriteByte(unsigned index, unsigned char value, void *bytes);
    void EncodeFirstLevel(void *blockTable, void *bytes);
};
} // namespace Pathfinding

using namespace Pathfinding;
unsigned char MapAbstractionBuilder::EncodeEdgeByte(int *record)
{
    int d = record[0] - record[2];
    if (d == 1)
        return (unsigned char)(record[3] | 0x60);
    if (d == -1)
        return (unsigned char)(record[3] | 0x20);
    if (d == blocksX)
        return (unsigned char)record[3];
    if (d == -blocksX)
        return (unsigned char)(record[3] | 0x40);
    if (d == blocksX + 1)
        return (unsigned char)(record[3] | 0xe0);
    if (d == blocksX - 1)
        return (unsigned char)(record[3] | 0x80);
    if (d == 1 - blocksX)
        return (unsigned char)(record[3] | 0xc0);
    if (d == -1 - blocksX)
        return (unsigned char)(record[3] | 0xa0);
    return 0;
}

// FUNCTION: 0x00A4EFB0
void MapAbstractionBuilder::EncodeFirstLevel(void *blockTable, void *bytes)
{
    std::vector<Entry> *table = (std::vector<Entry> *)blockTable;
    std::vector<unsigned char> *data = (std::vector<unsigned char> *)bytes;

    Entry *end = table->last;
    if (table->first > end)
        _invalid_parameter_noinfo();
    Entry *begin = table->first;
    if (begin > table->last)
        _invalid_parameter_noinfo();
    table->erase(std::vector<Entry>::make(table, begin), std::vector<Entry>::make(table, end));

    unsigned char *byteEnd = data->last;
    if (data->first > byteEnd)
        _invalid_parameter_noinfo();
    unsigned char *byteBegin = data->first;
    if (byteBegin > data->last)
        _invalid_parameter_noinfo();
    if (byteBegin != byteEnd)
    {
        int remaining = data->last - byteEnd;
        unsigned char *newEnd = byteBegin + remaining;
        if (remaining > 0)
            memmove_s(byteBegin, remaining, byteEnd, remaining);
        data->last = newEnd;
    }

    table->resize(cellsA.size());
    unsigned offset = 0;
    for (unsigned block = 0; block < cellsA.size(); ++block)
    {
        unsigned edges = cellsB[block].size();
        data->resize(
            ((ECBase::ECDynArray<unsigned char> *)bytes)->GetCount() + counts[block] * 2 + edges + counts[block], 0);

        unsigned edgeCount = 0;
        (*table)[block].count = (unsigned char)counts[block];
        offset += counts[block];
        (*table)[block].offset = (unsigned short)offset;

        int region = 0;
        unsigned centre = offset, back = centre - 1;
        for (; region < counts[block]; ++region)
        {
            WriteByte(back, 255, bytes);
            WriteByte(centre, (unsigned char)FindRegionCentreCell(block, region + 1), bytes);
            for (unsigned j = 0; j < cellsB[block].size(); ++j)
            {
                if (cellsB[block][j].fromRegion == region)
                {
                    EdgeRecord *edge = &cellsB[block][j];
                    WriteByte(offset + counts[block] * 2 + edgeCount, EncodeEdgeByte((int *)edge), bytes);
                    ++edgeCount;
                }
            }
            WriteByte(centre + 1, (unsigned char)edgeCount, bytes);
            --back;
            centre += 2;
        }
        offset += edgeCount + (*table)[block].count * 2;
    }
}

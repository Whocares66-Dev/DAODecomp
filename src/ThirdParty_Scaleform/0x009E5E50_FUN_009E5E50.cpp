struct Entry { unsigned first; unsigned second; };
class GFx_PagedPairArray {
public:
    unsigned count;
    unsigned capacity;
    int pad08;
    Entry** pages;
    void FUN_009E4BD0(unsigned);
    void Add(const Entry& entry);
};
// Appends an 8-byte entry to a paged table (1024 entries per page), growing it when needed.
// FUNCTION: 0x009E5E50
void GFx_PagedPairArray::Add(const Entry& entry)
{
    unsigned index = count >> 10;
    if (index >= capacity)
        FUN_009E4BD0(index);
    unsigned slot = count & 0x3ff;
    Entry* page = pages[index];
    page[slot] = entry;
    ++count;
}

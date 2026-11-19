void __cdecl _invalid_parameter_noinfo();

struct EntryRecord {
    unsigned short value;
    unsigned short pad;
};

struct EntryVec {
    int pad0;
    EntryRecord* first;
    EntryRecord* last;
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    EntryRecord& operator[](unsigned int i) {
        if (!(i < size()))
            _invalid_parameter_noinfo();
        return first[i];
    }
};

struct ByteVec {
    int pad0;
    unsigned char* first;
    unsigned char* last;
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    unsigned char& operator[](unsigned int i) {
        if (!(i < size()))
            _invalid_parameter_noinfo();
        return first[i];
    }
};

namespace Pathfinding {
class MapAbstractionBuilder {
public:
    char pad0[0x30];
    int blocksX;
    int blocksY;
    static int __stdcall ParentEntrance(void* offsets, void* bytes, unsigned int block, int k);
};
}

using namespace Pathfinding;

// FUNCTION: 0x00A4EBD0
int __stdcall MapAbstractionBuilder::ParentEntrance(void* offsets, void* bytes, unsigned int block, int k)
{
    EntryVec* o = (EntryVec*)offsets;
    unsigned int idx = (unsigned int)(*o)[block].value - k - 1;
    ByteVec* b = (ByteVec*)bytes;
    return (*b)[idx];
}

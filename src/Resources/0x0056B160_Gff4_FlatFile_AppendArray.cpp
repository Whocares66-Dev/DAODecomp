namespace Gff4 {
class File {
public:
    unsigned int AppendData(unsigned int size, unsigned int alignment, const void* data, bool hasCount, int count);
};

class FlatFile {
public:
    char pad0[0x40];
    unsigned int AppendArray(unsigned int count, const void* data);
};

struct FlatFile40 {
    void FUN_00827140(unsigned int* a, unsigned int* b);
};
}

// FUNCTION: 0x0056B160
unsigned int Gff4::FlatFile::AppendArray(unsigned int count, const void* data)
{
    if (count == 0) {
        return 0xffffffff;
    }
    unsigned int local[5];
    unsigned int r = ((Gff4::File*)this)->AppendData(4, 4, data, true, count);
    local[0] = r;
    local[1] = 0x80000008;
    ((Gff4::FlatFile40*)((char*)this + 0x40))->FUN_00827140(&local[2], local);
    return r;
}

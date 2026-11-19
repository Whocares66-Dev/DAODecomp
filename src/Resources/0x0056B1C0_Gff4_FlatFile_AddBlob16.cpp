namespace Gff4 {
class File {
public:
    unsigned int AppendData(unsigned int size, unsigned int alignment, const void* data, bool hasCount, unsigned int count);
};

class FlatFile {
public:
    char pad0[0x40];
    int AddBlob16(unsigned int count, void* src);
};

struct FlatSub {
    void FUN_00827140(unsigned int* a, unsigned int* b);
};
}

// FUNCTION: 0x0056B1C0
int Gff4::FlatFile::AddBlob16(unsigned int count, void* src)
{
    if (count == 0) {
        return -1;
    }
    unsigned int uVar1 = ((Gff4::File*)this)->AppendData(0x10, 0x10, src, true, count);
    unsigned int local[5];
    local[0] = uVar1;
    local[1] = 0x8000000c;
    ((Gff4::FlatSub*)((char*)this + 0x40))->FUN_00827140(local + 2, local);
    return uVar1;
}

namespace Gff4 {
class File {
public:
    unsigned int AppendData(unsigned int size, unsigned int alignment, const void* data, bool hasCount, int count);
};

class FlatFile {
public:
    char pad0[0x40];
    unsigned int WriteUIntList(unsigned int count, void* data);
    void FUN_00827140(int* a, int* b);
};
}

// FUNCTION: 0x007BAE90
unsigned int Gff4::FlatFile::WriteUIntList(unsigned int count, void* data)
{
    if (count == 0) {
        return (unsigned int)-1;
    }
    unsigned int uVar1 = ((Gff4::File*)this)->AppendData(4, 4, data, true, count);
    unsigned int local[5];
    local[0] = uVar1;
    local[1] = 0x80000005;
    ((Gff4::FlatFile*)((char*)this + 0x40))->FUN_00827140((int*)(local + 2), (int*)local);
    return uVar1;
}

namespace Gff4 {
class File {
public:
    unsigned int AppendData(unsigned int size, unsigned int alignment, const void* data, bool hasCount, int count);
};

class FlatFile {
public:
    char pad0[0x40];
    void FUN_00827140(unsigned int* a, unsigned int* b);
    unsigned int AppendByteArray(unsigned int count, const void* src);
};
}

// FUNCTION: 0x00580260
unsigned int Gff4::FlatFile::AppendByteArray(unsigned int count, const void* src)
{
    if (count == 0) {
        return (unsigned int)-1;
    }
    unsigned int uVar1 = ((Gff4::File*)this)->AppendData(1, 1, src, true, count);
    unsigned int local[5];
    local[0] = uVar1;
    local[1] = 0x80000000;
    ((Gff4::FlatFile*)((char*)this + 0x40))->FUN_00827140(&local[2], &local[0]);
    return uVar1;
}

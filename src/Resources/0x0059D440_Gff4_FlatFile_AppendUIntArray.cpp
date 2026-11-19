namespace Gff4 {
class File {
public:
    unsigned int AppendData(unsigned int size, unsigned int alignment, const void* data, bool hasCount, int count);
};

class FlatFile {
public:
    char pad0[0x40];
    void FUN_00827140(unsigned int* a, unsigned int* b);
    int AppendUIntArray(unsigned int count, unsigned int* data);
};
}

// FUNCTION: 0x0059D440
int Gff4::FlatFile::AppendUIntArray(unsigned int count, unsigned int* data)
{
    if (count == 0) {
        return -1;
    }
    unsigned int local[5];
    unsigned int r = ((Gff4::File*)this)->AppendData(4, 4, data, true, count);
    local[0] = r;
    local[1] = 0x80000004;
    ((Gff4::FlatFile*)((char*)this + 0x40))->FUN_00827140(local + 2, local);
    return r;
}

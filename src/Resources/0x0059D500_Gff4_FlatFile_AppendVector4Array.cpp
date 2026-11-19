namespace Gff4 {
class File {
public:
    unsigned int AppendData(unsigned int size, unsigned int alignment, const void* data, bool hasCount, int count);
};

class FlatFile {
public:
    char pad0[0x40];
    void FUN_00827140(unsigned int* a, unsigned int* b);
    int AppendVector4Array(unsigned int count, const void* src);
};
}

// FUNCTION: 0x0059D500
int Gff4::FlatFile::AppendVector4Array(unsigned int count, const void* src)
{
    unsigned int local[5];
    if (count == 0) {
        return -1;
    }
    unsigned int r = ((Gff4::File*)this)->AppendData(0x10, 0x10, src, true, count);
    local[0] = r;
    local[1] = 0x8000000a;
    ((Gff4::FlatFile*)((char*)this + 0x40))->FUN_00827140(local + 2, local);
    return r;
}

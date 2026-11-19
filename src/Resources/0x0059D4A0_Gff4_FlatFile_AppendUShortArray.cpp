namespace Gff4 {
class File {
public:
    unsigned int AppendData(unsigned int size, unsigned int alignment, const void* data, bool hasCount, unsigned int count);
};

class FlatFile {
public:
    char pad0[0x40];
    int AppendUShortArray(unsigned int count, const void* src);
};

class FlatMap {
public:
    void FUN_00827140(void* key, void* value);
};
}

// FUNCTION: 0x0059D4A0
int Gff4::FlatFile::AppendUShortArray(unsigned int count, const void* src)
{
    if (count == 0) {
        return -1;
    }
    unsigned int r = ((Gff4::File*)this)->AppendData(2, 2, src, true, count);
    unsigned int local[5];
    local[0] = r;
    local[1] = 0x80000002;
    ((Gff4::FlatMap*)((char*)this + 0x40))->FUN_00827140(local + 2, local);
    return r;
}

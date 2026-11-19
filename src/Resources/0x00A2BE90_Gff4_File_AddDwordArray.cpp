namespace Gff4 {
struct Sub {
    void FUN_00827140(unsigned int* a, unsigned int* b);
};

class File {
public:
    unsigned int AppendData(unsigned int size, unsigned int alignment, const void* data, bool hasCount, int count);
    char pad0[0x40];
    int AddDwordArray(unsigned int typeId, unsigned int count, void* data);
};
}

// FUNCTION: 0x00A2BE90
int Gff4::File::AddDwordArray(unsigned int typeId, unsigned int count, void* data)
{
    if (count == 0) {
        return -1;
    }
    unsigned int buf[5];
    unsigned int r = AppendData(4, 4, data, true, count);
    buf[1] = typeId | 0xe0000000;
    buf[0] = r;
    ((Sub*)((char*)this + 0x40))->FUN_00827140(&buf[2], buf);
    return r;
}

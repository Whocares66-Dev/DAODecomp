namespace Gff4 {
class File {
public:
    char pad0[0x40];
    unsigned int AppendData(unsigned int size, unsigned int alignment, const void* data, bool hasCount, int count);
    int AddCountedBlock(int count, const void* data);
};
}

struct Gff4Sub40 {
    void FUN_00827140(void* a, void* b);
};

// FUNCTION: 0x00A2BEF0
int Gff4::File::AddCountedBlock(int count, const void* data)
{
    if (count == 0)
        return -1;
    unsigned int uVar1 = AppendData(8, 4, data, true, count);
    int local_14[2];
    int local_c[3];
    local_14[0] = uVar1;
    local_14[1] = 0xa000ffff;
    ((Gff4Sub40*)((char*)this + 0x40))->FUN_00827140(local_c, local_14);
    return uVar1;
}

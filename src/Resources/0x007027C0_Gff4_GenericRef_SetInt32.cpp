namespace Gff4 {

class File {
public:
    void *NewInt32Value(const int *value);
};

class Block {
public:
    File *file;
    void FUN_004DC530(unsigned int offset, void *child);
    void WriteUint32(unsigned int offset, unsigned int *value);
};

class GenericRef {
public:
    Block *block;
    unsigned int offset;
    void SetInt32(int value);
};

}

// FUNCTION: 0x007027C0
void Gff4::GenericRef::SetInt32(int value)
{
    File *f = block->file;
    void *pvVar1 = f->NewInt32Value(&value);
    block->FUN_004DC530(offset + 4, pvVar1);
    value = 5;
    block->WriteUint32(offset, (unsigned int *)&value);
}

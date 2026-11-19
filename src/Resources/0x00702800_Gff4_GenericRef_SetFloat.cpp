namespace Gff4 {

class File {
public:
    void *NewFloatValue(const float *value);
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
    void SetFloat(float value);
};

// FUNCTION: 0x00702800
void GenericRef::SetFloat(float value)
{
    void *pvVar1;
    {
        File *f = block->file;
        float *pv = &value;
        pvVar1 = f->NewFloatValue(pv);
    }
    block->FUN_004DC530(offset + 4, pvVar1);
    *(unsigned int *)&value = 8;
    block->WriteUint32(offset, (unsigned int *)&value);
}

}

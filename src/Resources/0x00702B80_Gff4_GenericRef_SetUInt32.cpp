namespace Gff4 {

class File {
public:
    void *NewUInt32Value(const unsigned int *value);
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
    void SetUInt32(unsigned int value);
};

// FUNCTION: 0x00702B80
void GenericRef::SetUInt32(unsigned int value)
{
    File *f = block->file;
    void *p = f->NewUInt32Value(&value);
    block->FUN_004DC530(offset + 4, p);
    value = 4;
    block->WriteUint32(offset, &value);
}

}

#include <wchar.h>
namespace Gff4 {
struct BlockType {
    unsigned int value;
    BlockType(unsigned int v) : value(v) {}
    BlockType(const BlockType& o) : value(o.value) {}
};

class File {
public:
    void* NewBlockFwd(BlockType typeWord, unsigned int count, void* data);
};

class Block {
public:
    File* file;          // +0x00
    unsigned int typeWord;
    void* data;
    unsigned int size;
    void* buffer;        // +0x10
    void FUN_004DC530(unsigned int offset, void* p);
    void SetStringPtr(unsigned int offset, wchar_t** str);
};
}

// FUNCTION: 0x00475930
void Gff4::Block::SetStringPtr(unsigned int offset, wchar_t** str)
{
    wchar_t* data = *str;
    File* f = this->file;
    int len = wcslen(data) + 1;
    void* blk = f->NewBlockFwd(BlockType(0xe), len, data);
    this->FUN_004DC530(offset, blk);
}


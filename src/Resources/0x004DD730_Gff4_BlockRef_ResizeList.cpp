#include "Gff4/TypeWord.h"  // verified class header (tools/adopt.py)
namespace Gff4 {



class File {
public:
    bool GetTypeLayoutFwd(TypeWord typeWord, unsigned int count, unsigned int offset, unsigned int* outSize, unsigned int* outPadded, unsigned int* outAlign);
    void* NewBlockFwd(TypeWord typeWord, unsigned int count, void* data);
};

class Block {
public:
    File* file;   // +0
    __forceinline File* Prepare(unsigned& a, unsigned& b, unsigned& c) { File* f = file; c=b=a=0; return f; }
    bool FindChild(unsigned int offset, Block** child);
    void WriteUint32(unsigned int offset, unsigned int* value);
    void FUN_004DC680(unsigned int offset);
    void FUN_004DC530(unsigned int offset, void* child);
    void FUN_004DC750(unsigned int a, unsigned int b, unsigned int c);
};

class BlockRef {
public:
    Block* block;        // +0
    unsigned int unk4;   // +4
    unsigned int offset; // +8
    unsigned int GetListCount();
    void ResizeList(unsigned int count);
};

}

// FUNCTION: 0x004DD730
void Gff4::BlockRef::ResizeList(unsigned int count)
{
    unsigned int listCount = GetListCount();
    unsigned int n = count;
    if (n == 0) {
        block->FUN_004DC680(unk4);
        return;
    }
    if (n != listCount) {
        Gff4::Block* child = 0;
        if (block->FindChild(unk4, &child)) {
            TypeWord type(offset | 0x80000000);
            unsigned int outSize, outPadded, outAlign;
            block->Prepare(outSize,outPadded,outAlign)->GetTypeLayoutFwd(type,n,0,&outSize,&outPadded,&outAlign);
            Gff4::Block* target = *(Block* volatile*)&child;
            target->WriteUint32(0, &count);
            target->FUN_004DC750(outSize, outPadded, outAlign);
        } else {
            TypeWord type(offset | 0x80000000);
            void* created = block->file->NewBlockFwd(type, n, 0);
            block->FUN_004DC530(unk4, created);
        }
    }
}

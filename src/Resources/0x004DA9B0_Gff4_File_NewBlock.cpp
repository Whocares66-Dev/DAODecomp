#include "Gff4/File.h"
#include "Gff4/Block.h"
#include "Gff4/TypeWord.h"
#include <string.h>

namespace ECMemory {
void* __cdecl AllocateSwapped(int poolId, unsigned int size);
}

// Same-TU bodies (0x004D9450 and 0x004DA8E0):
Gff4::Block::Block(File* file, TypeWord typeWord, void* data, unsigned int size, unsigned int count)
{
    this->file = file;
    this->typeWord = typeWord.value;
    this->data = data;
    this->size = size;
    this->buffer = (void*)count;
    this->children = 0;
}

bool Gff4::File::GetTypeLayout(File* file, TypeWord typeWord, unsigned int count, unsigned int offset,
                               unsigned int* outSize, unsigned int* outPadded, unsigned int* outAlign)
{
    unsigned int pad = 0;
    unsigned int align = 0;
    unsigned int base = pad;
    unsigned int size;
    unsigned char flag = (unsigned char)(typeWord.value >> 31);
    if (typeWord.value != 0xe && !(flag & 1)) {
        size = file->GetTypeSize(typeWord);
        align = file->GetTypeAlignment(typeWord);
    } else {
        unsigned int elementSize = 0;
        base = 4;
        if (typeWord.value == 0xe) {
            elementSize = 2;
            align = 2;
        } else if (((unsigned char)(typeWord.value >> 31)) & 1) {
            elementSize = file->GetTypeSize(TypeWord(typeWord.value & 0x7fffffff));
            align = file->GetTypeAlignment(TypeWord(typeWord.value & 0x7fffffff));
        }
        size = elementSize * count + base;
        pad = -(int)offset & 3;
    }
    *outSize = size;
    *outPadded = (align - (pad + base + offset) % align) % align + pad;
    *outAlign = align;
    return true;
}

// FUNCTION: 0x004DA9B0
Gff4::Block* Gff4::File::NewBlock(File* ctx, TypeWord typeWord, unsigned int count, void* data)
{
    unsigned int size = 0;
    unsigned int padded = 0;
    unsigned int align = 0;
    GetTypeLayout(ctx, typeWord, count, 0, &size, &padded, &align);

    unsigned int total = size + padded;
    int poolId = 0;
    if (align != 0) {
        align = (unsigned int)((int)align >> 1);
        while ((int)align > 0) {
            align = (unsigned int)((int)align >> 1);
            ++poolId;
        }
    }

    void* buffer = ECMemory::AllocateSwapped(poolId, total);
    char* blockData = (char*)buffer + padded;
    memset(buffer, 0xff, total);

    Block* block = new Block(this, typeWord, blockData, size, (unsigned int)buffer);
    if (((unsigned char)(typeWord.value >> 31) & 1) || typeWord.value == 0xe) {
        *(unsigned int*)blockData = count;
        blockData += 4;
        size -= 4;
    }
    if (data != 0) {
        memcpy(blockData, data, size);
    }
    return block;
}

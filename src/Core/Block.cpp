#include "ECPrivate/Block.h"

// From src/Core/0x004B97F0_ECPrivate_Block_GetFooter.cpp
// FUNCTION: 0x004B97F0
void* ECPrivate::Block::GetFooter(void* block)
{
    if (block != 0) {
        return (char*)block + ((Block*)block)->size - 8;
    }
    return 0;
}

// From src/Core/0x004B9880_ECPrivate_Block_GetFooterTag.cpp
// FUNCTION: 0x004B9880
unsigned int ECPrivate::Block::GetFooterTag(void* block)
{
    void* footer = GetFooter(block);
    if (footer != 0) {
        return *(unsigned int*)((char*)footer + 4);
    }
    return 0;
}

// From src/Core/0x004B9A00_ECPrivate_Block_TryMerge.cpp
// FUNCTION: 0x004B9A00
bool ECPrivate::Block::TryMerge(void* a, void* b)
{
    Block* block;
    Block* other;
    if (b < a) {
        block = (Block*)b;
        other = (Block*)a;
    } else {
        block = (Block*)a;
        other = (Block*)b;
    }
    if (block != 0 && other != 0 && (char*)block + block->size == (char*)other) {
        unsigned int size = other->size + block->size;
        block->size = size;
        unsigned int* footer = (unsigned int*)GetFooter(block);
        *footer = size;
        return true;
    }
    return false;
}

// From src/Core/0x004B9A50_ECPrivate_Block_SetFooter.cpp
// FUNCTION: 0x004B9A50
void ECPrivate::Block::SetFooter(void* block, unsigned int size, unsigned int tag)
{
    unsigned int* footer = (unsigned int*)GetFooter(block);
    footer[0] = size;
    footer[1] = tag;
}

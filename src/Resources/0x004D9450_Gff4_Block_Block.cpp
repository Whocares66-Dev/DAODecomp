#include "Gff4/Block.h"  // verified class header (tools/adopt.py)
namespace Gff4 {
class File;

}

// FUNCTION: 0x004D9450
Gff4::Block::Block(File* file, unsigned int typeWord, void* data, unsigned int size, unsigned int count)
{
    this->file = file;
    this->typeWord = typeWord;
    this->data = data;
    this->size = size;
    this->buffer = (void*)count;
    this->children = 0;
}

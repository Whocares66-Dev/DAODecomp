#include "Gff4/TypeWord.h"  // verified class header (tools/adopt.py)
#include "Gff4/Block.h"
#include "Gff4/File.h"
namespace Gff4 {



}

// FUNCTION: 0x007025B0
void* Gff4::File::NewInt32Value(const int* value) {
    Block* block = NewBlockFwd(TypeWord(5), 0, 0);
    block->WriteUint32(0, (unsigned int*)value);
    return block;
}

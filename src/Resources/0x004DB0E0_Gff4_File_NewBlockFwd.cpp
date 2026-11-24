#include "Gff4/TypeWord.h"  // verified class header (tools/adopt.py)
#include "Gff4/File.h"
namespace Gff4 {


}

// FUNCTION: 0x004DB0E0
Gff4::Block* Gff4::File::NewBlockFwd(TypeWord typeWord, unsigned int count, void* data) {
    return NewBlock(this, typeWord, count, data);
}

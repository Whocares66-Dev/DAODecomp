#include "Gff4/TypeWord.h"  // verified class header (tools/adopt.py)
#include "Gff4/Field.h"  // verified class header (tools/adopt.py)
#include "Gff4/File.h"
namespace Gff4 {



}

// FUNCTION: 0x007025E0
void* Gff4::File::NewFloatValue(const float* value) {
    Gff4::Field* f = (Gff4::Field*)NewBlockFwd(Gff4::TypeWord(8), 0, 0);
    f->StoreFloat(0, (float*)value);
    return f;
}

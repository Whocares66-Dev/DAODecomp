#include "Gff4/FlatFile.h"

// FUNCTION: 0x0056AE80
unsigned int Gff4::FlatFile::SetRootTemplate(void* tmpl) {
    // the aligned copy is the call's temporary, destroyed after Reset
    return Reset(MakeAlignedStruct(*(Template*)tmpl));
}

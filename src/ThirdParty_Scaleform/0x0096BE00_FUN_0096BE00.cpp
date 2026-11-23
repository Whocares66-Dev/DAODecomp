#include "GRefCountBase.h"
// These independently verified headers both declare the GFile hierarchy.
namespace GFileHeader {
#include "GFile.h"
}
#include "GDelegatedFile.h"

// FUNCTION: 0x0096BE00
void GDelegatedFile::slot7() {
    pFile->slot7();
}

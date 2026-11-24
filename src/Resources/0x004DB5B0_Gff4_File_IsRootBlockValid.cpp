#include "Gff4/RootedFile.h"

// FUNCTION: 0x004DB5B0
bool Gff4::RootedFile::IsRootBlockValid()
{
    return IsBlockSizeValid(rootBlock);
}

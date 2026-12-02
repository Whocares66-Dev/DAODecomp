#include "CExoGFF.h"
#include "ECFileAccess/Aliases.h"

// From src/Resources/0x00A38860_CExoGFF_CExoGFF.cpp
// FUNCTION: 0x00A38860
CExoGFF::~CExoGFF()
{
}

// From src/Resources/0x00A388F0_CExoGFF_CExoGFF.cpp
// FUNCTION: 0x00A388F0
CExoGFF::CExoGFF(void *filename, unsigned short type)
    : CResGFF(type,
              ECFileAccess::Aliases::Get()->GetExtensionForType((int *)&(const int &)(int)type).ToUpperAscii().c_str(),
              (ResRef *)filename)
{
    ((CResRef *)&ref68)->CopyLowered(*(const CResRef *)filename);
    unkD0 = 0;
}

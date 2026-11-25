#include "Gff4/RootedFile.h"

#include "CCCreatureStats.h"


// FUNCTION: 0x0071DE50
unsigned int __cdecl CCCreatureStats::SaveSchema(void* builder)
{
    Gff4::Template t(0x31535243);
    CCCreatureStats::SaveSchema_Fields(&t, (unsigned char)(unsigned int)builder);
    return ((Gff4::RootedFile*)builder)->AddTemplate(&t);
}

#include "Gff4/RootedFile.h"

class CCCreatureStats {
public:
    static void __cdecl SaveSchema_Fields(void* builder, unsigned char flag);
    static unsigned int __cdecl SaveSchema(void* builder);
};

// FUNCTION: 0x0071DE50
unsigned int __cdecl CCCreatureStats::SaveSchema(void* builder)
{
    Gff4::Template t(0x31535243);
    CCCreatureStats::SaveSchema_Fields(&t, (unsigned char)(unsigned int)builder);
    return ((Gff4::RootedFile*)builder)->AddTemplate(&t);
}

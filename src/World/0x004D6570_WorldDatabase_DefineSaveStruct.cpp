#include "WorldDatabase/IdPool.h"


namespace WorldDatabase {

// FUNCTION: 0x004D6570
void DefineSaveStruct(Gff4::Template* templ, Gff4::RootedFile* registry)
{
    unsigned int v = IdPool::DefineSaveStruct(registry);
    templ->AddField(0x4074, Gff4::FieldType(v | 0xc0000000));
}

}


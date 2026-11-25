#include "WorldDatabase.h"

// FUNCTION: 0x004D6570
void WorldDatabase::DefineSaveStruct(Gff4::Template* templ, Gff4::RootedFile* registry)
{
    unsigned int v = IdPool::DefineSaveStruct(registry);
    templ->AddField(0x4074, Gff4::FieldType(v | 0xc0000000));
}

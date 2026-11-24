#include "../../include/WorldDatabase/IdPool.h"

// From src/World/0x004D5920_WorldDatabase_IdPool_IdPool.cpp
// FUNCTION: 0x004D5920
WorldDatabase::IdPool::IdPool(unsigned int first, unsigned int last) throw()
{
    if (first == 0) {
        first = 1;
    }
    this->first = first;
    this->last = last;
    this->lastGiven = first - 1;
    this->wrapped = 0;
}

// From src/World/0x004D5A20_WorldDatabase_IdPool_Save.cpp
// FUNCTION: 0x004D5A20
void WorldDatabase::IdPool::Save(Gff4::BlockRef* writer, unsigned int group)
{
    writer->SetUInt32(0x4075, &group);
    writer->SetUInt32(0x4076, &this->lastGiven);
}

// From src/World/0x004D5CD0_WorldDatabase_IdPool_Load.cpp
// FUNCTION: 0x004D5CD0
void WorldDatabase::IdPool::Load(void* saveStruct)
{
    unsigned int v = ((Gff4::BlockRef*)saveStruct)->GetRawDword(0x4076, &this->lastGiven);
    if (v < this->last && v >= this->first) {
        this->lastGiven = v;
    }
}

static __forceinline void AddFieldInline(Gff4::Template& t, unsigned int id, unsigned int v)
{
    t.AddField(id, Gff4::FieldType(v));
}

// From src/World/0x004D64C0_WorldDatabase_IdPool_DefineSaveStruct.cpp
// FUNCTION: 0x004D64C0
int WorldDatabase::IdPool::DefineSaveStruct(Gff4::RootedFile* r)
{
    Gff4::Template local(0x45424457);
    AddFieldInline(local, 0x4075, 4);
    AddFieldInline(local, 0x4076, 4);
    return r->AddTemplate(&local);
}

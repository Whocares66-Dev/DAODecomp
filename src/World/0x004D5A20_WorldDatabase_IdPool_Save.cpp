namespace Gff4 {
class BlockRef {
public:
    void SetUInt32(unsigned int fieldId, void* value);
};
}

namespace WorldDatabase {
class IdPool {
public:
    int unk0;
    int unk4;
    unsigned int lastGiven;
    unsigned char wrapped;

    void Save(Gff4::BlockRef* writer, unsigned int group);
};
}

// FUNCTION: 0x004D5A20
void WorldDatabase::IdPool::Save(Gff4::BlockRef* writer, unsigned int group)
{
    writer->SetUInt32(0x4075, &group);
    writer->SetUInt32(0x4076, &this->lastGiven);
}

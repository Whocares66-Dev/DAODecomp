namespace Gff4 {
class BlockRef {
public:
    unsigned int GetRawDword(unsigned int fieldId, unsigned int* value);
};
}

namespace WorldDatabase {
class IdPool {
public:
    unsigned int first;
    unsigned int last;
    unsigned int lastGiven;
    unsigned char wrapped;

    void Load(void* saveStruct);
};
}

// FUNCTION: 0x004D5CD0
void WorldDatabase::IdPool::Load(void* saveStruct)
{
    unsigned int v = ((Gff4::BlockRef*)saveStruct)->GetRawDword(0x4076, &this->lastGiven);
    if (v < this->last && v >= this->first) {
        this->lastGiven = v;
    }
}

namespace Gff4 {
class BlockRef {
public:
    float GetFloat(unsigned int fieldId, float* value);
};
}

class CreaturePropertySimple {
public:
    int pad0[0x13];   // +0x00 .. +0x4C
    float base;       // +0x4C
    void ReadFromSave(void* structReaderOrWriter);
};

class CreaturePropertyAttribute : public CreaturePropertySimple {
public:
    int pad1;         // +0x50
    float modifier;   // +0x54
    void ReadFromSave(void* structReaderOrWriter);
};

// FUNCTION: 0x0079D200
void CreaturePropertyAttribute::ReadFromSave(void* structReaderOrWriter)
{
    CreaturePropertySimple::ReadFromSave(structReaderOrWriter);
    modifier = reinterpret_cast<Gff4::BlockRef*>(structReaderOrWriter)->GetFloat(0x3fad, &modifier);
}

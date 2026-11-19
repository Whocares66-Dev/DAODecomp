namespace Gff4 {
class BlockRef {
public:
    void SetFloat(unsigned int fieldId, float* value);
};
}

class CreaturePropertySimple {
public:
    int pad0[0x15];   // +0x00 .. +0x53 (stand-in for the base data)
    void WriteToSave(void* structReaderOrWriter);
};

class CreaturePropertyAttribute : public CreaturePropertySimple {
public:
    float modifier;   // +0x54
    void WriteToSave(void* structReaderOrWriter);
};

// FUNCTION: 0x0079CA00
void CreaturePropertyAttribute::WriteToSave(void* structReaderOrWriter)
{
    CreaturePropertySimple::WriteToSave(structReaderOrWriter);
    reinterpret_cast<Gff4::BlockRef*>(structReaderOrWriter)->SetFloat(0x3fad, &modifier);
}

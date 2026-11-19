namespace Gff4 {
class BlockRef {
public:
    void SetInt32(unsigned int fieldId, void* value);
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

class CreaturePropertyDepletable : public CreaturePropertyAttribute {
public:
    int pad58;                          // +0x58
    float current;                      // +0x5C
    int pad60;                          // +0x60
    int regenerationPropertyNonCombat;  // +0x64
    int pad68;                          // +0x68
    int regenerationPropertyCombat;     // +0x6C
    void WriteToSave(void* structReaderOrWriter);
};

// FUNCTION: 0x0079CA80
void CreaturePropertyDepletable::WriteToSave(void* structReaderOrWriter)
{
    CreaturePropertyAttribute::WriteToSave(structReaderOrWriter);
    reinterpret_cast<Gff4::BlockRef*>(structReaderOrWriter)->SetFloat(0x3fae, &current);
    reinterpret_cast<Gff4::BlockRef*>(structReaderOrWriter)->SetInt32(0x3fb0, &regenerationPropertyNonCombat);
    reinterpret_cast<Gff4::BlockRef*>(structReaderOrWriter)->SetInt32(0x3faf, &regenerationPropertyCombat);
}

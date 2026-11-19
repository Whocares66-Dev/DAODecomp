namespace Gff4 {
class BlockRef {
public:
    float GetFloat(unsigned int fieldId, float* value);
    int GetRawDword(unsigned int fieldId, int* value);
};
}

class CreaturePropertyAttribute {
public:
    char pad0[0x5c];
    void ReadFromSave(void* structReaderOrWriter);
};

class CreaturePropertyDepletable {
public:
    char pad0[0x5c];
    float current;                      // +0x5C
    int unk60;                          // +0x60
    int regenerationPropertyNonCombat;  // +0x64
    int unk68;                          // +0x68
    int regenerationPropertyCombat;     // +0x6C
    char pad1[0x78 - 0x70];
    float minimumCurrent;               // +0x78
    void ReadFromSave(void* structReaderOrWriter);
};

// FUNCTION: 0x0079D230
void CreaturePropertyDepletable::ReadFromSave(void* structReaderOrWriter)
{
    reinterpret_cast<CreaturePropertyAttribute*>(this)->ReadFromSave(structReaderOrWriter);
    Gff4::BlockRef* r = reinterpret_cast<Gff4::BlockRef*>(structReaderOrWriter);
    current = r->GetFloat(0x3fae, &current);
    regenerationPropertyNonCombat = r->GetRawDword(0x3fb0, &regenerationPropertyNonCombat);
    regenerationPropertyCombat = r->GetRawDword(0x3faf, &regenerationPropertyCombat);
}

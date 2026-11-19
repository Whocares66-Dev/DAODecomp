class CDataArrays {
public:
    void* GetObject(int index);
};

class CCCreature {
public:
    int pad0[0x44 / 4];
    void* GetCastRecord();
    void FillCastRecordFromEffect(CDataArrays* effect);
};

// FUNCTION: 0x006A3B90
void CCCreature::FillCastRecordFromEffect(CDataArrays* effect)
{
    if (*(unsigned int*)((char*)effect + 0x44) != 0)
    {
        unsigned int* record = (unsigned int*)GetCastRecord();
        if (record != 0)
        {
            *record = *(unsigned int*)((char*)effect + 0x44);
            record[1] = (unsigned int)effect->GetObject(1);
        }
    }
}

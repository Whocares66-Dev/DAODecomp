// Candidate for 0x006FDCF0 ArmyControl::ReadFromSave.

namespace Gff4 {

class BlockRef {
public:
    void* block;         // +0
    unsigned int unk4;   // +4
    unsigned int offset; // +8
    unsigned short GetUInt16(int fieldId, short* defaultValue);
    void GetStructListField(void* out, unsigned int id);
    unsigned int GetListCount();
    void* GetStructListElement(void* out, unsigned int index);
    unsigned char GetUInt8(unsigned int id, unsigned char* defaultValue);
};

}

class Stub {
public:
    void* GetAddress_0xC();
};

class ArmyInfo {
public:
    void ReadFromSave(void* saveStruct);
};

class ArmyControl {
public:
    char pad0[0x94];
    Stub enabled;
    ArmyInfo* FindArmyInfoById(unsigned int id);
    void ForScript_SetPlotActionSet(unsigned int v);
    void ReadFromSave(Gff4::BlockRef* saveStruct);
};

// FUNCTION: 0x006FDCF0
void ArmyControl::ReadFromSave(Gff4::BlockRef* saveStruct)
{
    Gff4::BlockRef list;
    int tmp[3];
    Gff4::BlockRef cur;
    ArmyInfo* info;
    if (saveStruct->block != 0) {
        saveStruct->GetStructListField(&list, 0x41cb);
        if (list.block != 0) {
            cur.block = 0;
            cur.unk4 = 0;
            cur.offset = 0;
            unsigned int count = list.GetListCount();
            for (unsigned int index = 0; index < count; index++) {
                {
                    Gff4::BlockRef* elem = (Gff4::BlockRef*)list.GetStructListElement(tmp, index);
                    cur = *elem;
                    if (cur.block != 0) {
                        int d = 0;
                        unsigned int id = cur.GetUInt16(0x41cc, (short*)&d);
                        info = FindArmyInfoById(id);
                        if (info != 0) {
                            info->ReadFromSave(&cur);
                        }
                    }
                }
            }
        }
        bool value;
        {
            int d = 0;
            value = saveStruct->GetUInt8(0x41c9, (unsigned char*)&d) != 0;
        }
        bool* p = (bool*)enabled.GetAddress_0xC();
        *p = value;
        unsigned int actionSet;
        {
            int d = 0;
            actionSet = saveStruct->GetUInt8(0x41ca, (unsigned char*)&d);
        }
        ForScript_SetPlotActionSet(actionSet);
    }
}

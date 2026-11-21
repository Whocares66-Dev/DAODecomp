namespace std {
class wstring {
public:
    int pad[7];
    char FUN_004C0E80(const wchar_t* s);
};
}

namespace Gff4 {
class BlockRef {
public:
    void* a;
    int unk4, unk8;
    bool HasField(unsigned int id);
    void SetUInt16(unsigned int id, unsigned short* value);
    void SetUInt8(unsigned int id, void* value);
    void SetFloat(unsigned int id, float* value);
    void SetStringById(unsigned int id, void* value);
    void* GetStructFieldRef(void* out, unsigned int id);
    void ResizeList(unsigned int n);
    void SetListUInt8(unsigned int index, unsigned char* value);
};
}

class ScriptBackend {
public:
    float ForScript_GetCreatureGoreLevel();
};

class CAppearance {
public:
    char pad0[0x50];
    unsigned char gender;              // +0x50
    char pad1[0x58 - 0x51];
    unsigned short appearanceType;     // +0x58
    unsigned short originalAppearanceType; // +0x5A
    char pad2[0x5D - 0x5C];
    unsigned char decapitated;         // +0x5D
    char pad3[0x1C8 - 0x5E];
    std::wstring headMorphName;        // +0x1C8

    float ForScript_GetCreatureGoreLevel();
    unsigned char GetSlotHeraldry(unsigned char slot);
    void SaveToStruct(void* saveStruct);
};

// FUNCTION: 0x00748E90
void CAppearance::SaveToStruct(void* saveStruct)
{
    unsigned int tmp;
    Gff4::BlockRef* blk = (Gff4::BlockRef*)saveStruct;
    if (blk->HasField(0x3fc1)) {
        tmp = appearanceType;
        blk->SetUInt16(0x3fc1, (unsigned short*)&tmp);
    }
    if (blk->HasField(0x3fc7)) {
        tmp = originalAppearanceType;
        blk->SetUInt16(0x3fc7, (unsigned short*)&tmp);
    }
    if (blk->HasField(0x3fc2)) {
        *(unsigned char*)&tmp = gender;
        blk->SetUInt8(0x3fc2, &tmp);
    }
    if (blk->HasField(0x3fc4)) {
        *(float*)&tmp = ForScript_GetCreatureGoreLevel();
        blk->SetFloat(0x3fc4, (float*)&tmp);
    }
    if (blk->HasField(0x3fc5)) {
        *(unsigned char*)&tmp = decapitated;
        blk->SetUInt8(0x3fc5, &tmp);
    }
    if (blk->HasField(0x3fc6)) {
        Gff4::BlockRef local_c;
        blk->GetStructFieldRef(&local_c, 0x3fc6);
        if (local_c.a != 0) {
            local_c.ResizeList(7);
            unsigned char slot = 0;
            unsigned int index = 0;
            do {
                *(unsigned char*)&tmp = GetSlotHeraldry(slot);
                local_c.SetListUInt8(index, (unsigned char*)&tmp);
                slot = slot + 1;
                index = index + 1;
            } while (slot < 7);
        }
    }
    if (blk->HasField(0x3fc8)) {
        if (headMorphName.FUN_004C0E80(L"Head_Morph")) {
            blk->SetStringById(0x3fc8, &headMorphName);
        }
    }
}


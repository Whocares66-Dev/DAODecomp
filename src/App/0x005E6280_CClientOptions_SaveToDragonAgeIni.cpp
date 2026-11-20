namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

class ListWithDefault {
public:
    char pad[0x50];
    ~ListWithDefault();
};

class IniFile {
public:
    IniFile();
    ~IniFile() { Clear(); }
    void Clear();
    std::wstring path;
    ListWithDefault list;
};

class Stub {
public:
    void NoOp();
};

namespace SmartData {
class SmartObject {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
    virtual void* GetOwner();
    char pad0[0x58 - 0x04];
};
}

class SaveBlock {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void* Slot21(unsigned int size);
};

class CClientOptions : public SmartData::SmartObject {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~CClientOptions();
    void ApplyVideoSelections();
    void SaveGroupToIni(unsigned int group, void* path);
    void SaveToDragonAgeIni();
    char pad1[0x57c - 0x58];
    Stub field_57C;
};

// FUNCTION: 0x005E6280
void CClientOptions::SaveToDragonAgeIni()
{
    ApplyVideoSelections();
    SaveBlock* blk = (SaveBlock*)((char*)this + 0x58);
    blk->Slot21(0x410);
    IniFile ini;
    for (int i = 0; i < 6; ++i) {
        SaveGroupToIni(i, &ini);
    }
    field_57C.NoOp();
}

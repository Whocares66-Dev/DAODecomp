namespace Gff4 {
class BlockRef {
public:
    bool HasField(unsigned int id);
    void SetStringById(unsigned int id, void* value);
    void SetTlkString(unsigned int id, void* value);
    void SetInt8(unsigned int fieldId, char* value);
};
}

class CGameObject {
public:
    void SaveToStruct(void* saveBlock);
};

class Stub {
public:
    void* GetAddress_0xC();
    unsigned char GetByte_0xC();
};

namespace SmartData {
template<class T> class Attribute {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54(int v);
    T Get();
    void* observableVftable;
    void* observers;
    T value;
};
}

class TlkStringAttribute {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
};

class MapLocation {
public:
    char pad0[0x88];
    SmartData::Attribute<int> state;
    SmartData::Attribute<int> lastState;
    char pad1[0xC8 - 0xA8];
    TlkStringAttribute name;
    char pad2[0x130 - 0xCC];
    TlkStringAttribute tag;
    char pad3[0x1A8 - 0x134];
    SmartData::Attribute<bool> recentlyActivated;
    unsigned char activatedOnce;
    void SaveToStruct(void* saveStruct);
};

// FUNCTION: 0x007F6B60
void MapLocation::SaveToStruct(void* saveStruct)
{
    if (*(int*)saveStruct != 0) {
        ((CGameObject*)this)->SaveToStruct(saveStruct);
        Gff4::BlockRef* b = (Gff4::BlockRef*)saveStruct;
        if (b->HasField(0x419e)) {
            b->SetTlkString(0x419e, ((Stub*)&name)->GetAddress_0xC());
        }
        b->SetStringById(0x4193, ((Stub*)&tag)->GetAddress_0xC());
        char v = (char)state.Get();
        b->SetInt8(0x4194, &v);
        if (b->HasField(0x4199)) {
            v = (char)lastState.Get();
            b->SetInt8(0x4199, &v);
        }
        v = (char)((Stub*)&recentlyActivated)->GetByte_0xC();
        b->SetInt8(0x4195, &v);
        if (b->HasField(0x4198)) {
            v = (char)activatedOnce;
            b->SetInt8(0x4198, &v);
        }
    }
}

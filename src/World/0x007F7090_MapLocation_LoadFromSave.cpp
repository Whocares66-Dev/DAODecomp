// Candidate for 0x007F7090 MapLocation::LoadFromSave. Check: python tools/daocheck.py <this file>

namespace std {
class wstring {
public:
    int pad[7];
    ~wstring();
};
}

class LocString {
public:
    unsigned char resolved;
    char pad0[3];
    int talkTableId;
    std::wstring text;
    unsigned char flags[3];
    void* GetText();
};

namespace Gff4 {
class BlockRef {
public:
    bool HasField(unsigned int id);
    unsigned int GetRawDword(unsigned int id, unsigned int* out);
    unsigned char GetUInt8(unsigned int id, unsigned char* defaultValue);
    LocString GetTlkString(unsigned int id, void* defaultValue);
};
}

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
    virtual void vf54(T v);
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
    virtual void vf54(void* v);
    char pad[0x34 - 4];
};

class MapLocation {
public:
    char pad0[4];
    SmartData::Attribute<int> field4;
    int pad14;
    char pad1[0x74 - 0x18];
    SmartData::Attribute<int> type;
    int terrain;
    SmartData::Attribute<int> state;
    SmartData::Attribute<int> lastState;
    char pad2[0xC8 - 0xA8];
    TlkStringAttribute name;
    char pad3[0x130 - 0xFC];
    char pad4[0x1A8 - 0x130];
    SmartData::Attribute<bool> recentlyActivated;
    unsigned char activatedOnce;
    void LoadFromSave(void* saveStruct);
};

// FUNCTION: 0x007F7090
void MapLocation::LoadFromSave(void* saveStruct)
{
    Gff4::BlockRef* s = (Gff4::BlockRef*)saveStruct;
    unsigned int v;
    if (*(int*)saveStruct != 0) {
        if (s->HasField(0x17)) {
            v = 0;
            field4.vf54((int)s->GetRawDword(0x17, &v));
        }
        if (s->HasField(0x419e)) {
            v = 0;
            LocString loc = s->GetTlkString(0x419e, &v);
            void* t = loc.GetText();
            if (*(int*)((char*)t + 0x14) != 0) {
                name.vf54(&loc);
            }
        }
        if (s->HasField(0x4199)) {
            v = 0;
            lastState.vf54((int)(char)s->GetUInt8(0x4199, (unsigned char*)&v));
        }
        {
            v = 0;
            state.vf54((int)(char)s->GetUInt8(0x4194, (unsigned char*)&v));
        }
        {
            v = 0;
            recentlyActivated.vf54(s->GetUInt8(0x4195, (unsigned char*)&v) == 1);
        }
        if (s->HasField(0x4198)) {
            v = 0;
            unsigned char b = s->GetUInt8(0x4198, (unsigned char*)&v);
            activatedOnce = b != 0;
        }
    }
}





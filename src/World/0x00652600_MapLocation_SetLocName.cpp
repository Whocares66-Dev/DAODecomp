// Candidate for 0x00652600 MapLocation::SetLocName.

namespace std {
class wstring {
public:
    int pad[7];
    wstring& operator=(const wstring& other);
};
}

class Stub {
public:
    void* GetAddress_0xC();
};

struct LocData {
    unsigned char flag0;
    int unk4;
    std::wstring text;
    unsigned char b24;
    unsigned char b25;
    unsigned char b26;
};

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
    char pad0[0xC8];
    TlkStringAttribute name;
    void SetLocName(void* update);
};

// FUNCTION: 0x00652600
void MapLocation::SetLocName(void* update)
{
    LocData* d = (LocData*)((Stub*)&name)->GetAddress_0xC();
    LocData* u = (LocData*)update;
    d->flag0 = u->flag0;
    d->unk4 = u->unk4;
    d->text = u->text;
    d->b24 = u->b24;
    d->b25 = u->b25;
    d->b26 = u->b26;
    name.vf24();
}

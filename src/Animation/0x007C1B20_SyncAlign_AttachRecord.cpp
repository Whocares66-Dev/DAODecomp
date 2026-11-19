// Candidate for 0x007C1B20 SyncAlign::AttachRecord. Check: python tools/daocheck.py <this file>

class CCCreature;
class CClientExoApp;
class SyncAlign;

extern CClientExoApp* g_clientExoApp;

namespace SmartData {
class Attribute {
public:
    int Get();
    int unk0;
};
}

struct SyncRecord {
    int pad0[3];
    float rate;
};

class CClientExoApp {
public:
    int GetCreatureById(int id);
};

class CCCreature {
public:
    int pad0;
    SmartData::Attribute attr;
    int pad1[(0x748 - 0x8) / 4];
};

class SyncAlign;

class SyncAlign {
public:
    SyncRecord* GetRecord();
    void UpdateRecord();
    void AttachRecord(unsigned char flag);

    int partnerId;
    int followerId;
    CCCreature* owner;
    void* record;
};

// FUNCTION: 0x007C1B20
void SyncAlign::AttachRecord(unsigned char flag)
{
    int* piVar1 = (int*)GetRecord();
    int iVar2 = g_clientExoApp->GetCreatureById(partnerId);
    *piVar1 = iVar2;
    piVar1[1] = 0;
    *(unsigned char*)(piVar1 + 4) = 0;
    if (iVar2 != 0) {
        *(unsigned char*)((char*)piVar1 + 0x11) = flag;
        int v = owner->attr.Get();
        *(int*)(iVar2 + 0x748) = v;
        UpdateRecord();
    }
}

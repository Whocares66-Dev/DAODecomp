// Stand-ins for the types this function touches.
namespace std {
    struct wstring {
        char buf[0x1c];
        wstring();
        ~wstring();
    };
}

namespace SmartData {
    class Attribute {
    public:
        int Get();
    };
}

namespace ECBase { namespace ECString {
    void __cdecl Format(void* dest, unsigned short* format, ...);
} }

class ItemLocation {
public:
    int GetItemCount();
};

class OnlineFeatures {
public:
    void SendOnlineTelemetry(unsigned int a, unsigned int b, void* c, int d);
};

class EclipseGame {
public:
    static EclipseGame* Get();
    OnlineFeatures* GetOnlineFeatures();
};

class CCArea {
public:
    char pad0[0x184];
    char unk184[0x14];
    unsigned int unk198;
};
class CCCreature {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual CCArea* GetArea();
    char pad4[0x11c];
    float unk120;
    float unk124;
};

class CClientExoApp {
public:
    CCCreature* GetCreatureById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;
class CCParty;
int __fastcall ControlledCreatureId(CCParty*);

class Inventory {
public:
    char pad0[8];
    SmartData::Attribute itemLocationAttr;
};

class CCParty {
public:
    char pad0[0x19c];
    Inventory* inventory;
    char pad1[0x43b - 0x1a0];
    bool inventoryFullTelemetrySent;
    void SendInventoryFullTelemetry(bool* added);
};

// FUNCTION: 0x0062F820
void CCParty::SendInventoryFullTelemetry(bool* added)
{
    bool sent = this->inventoryFullTelemetrySent;
    if (sent) {
        return;
    }
    if (EclipseGame::Get() == 0) {
        return;
    }
    Inventory* inv = this->inventory;
    if (inv == 0) {
        return;
    }
    SmartData::Attribute* attr = &inv->itemLocationAttr;
    if (attr->Get() == 0) {
        return;
    }
    ItemLocation* loc = (ItemLocation*)attr->Get();
    if (*added) {
        return;
    }
    int count2 = ((SmartData::Attribute*)((char*)loc + 0x28))->Get();
    int n = loc->GetItemCount();
    if (n < count2) {
        return;
    }
    CClientExoApp* app = g_clientExoApp;
    int id = ControlledCreatureId((CCParty*)((char*)this - 0x70));
    CCCreature* c = app->GetCreatureById(id);
    if (c == 0) {
        return;
    }
    if (c->GetArea() == 0) {
        return;
    }
    std::wstring str;
    CCArea* o = c->GetArea();
    char* s;
    if (o->unk198 >= 8) {
        s = *(char**)o->unk184;
    } else {
        s = o->unk184;
    }
    ECBase::ECString::Format(&str, (unsigned short*)L"%s/%.2f/%.2f", s,
        (double)c->unk120, (double)c->unk124);
    EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(0x47414d45, 0x49425447, &str, 0);
    this->inventoryFullTelemetrySent = true;
}



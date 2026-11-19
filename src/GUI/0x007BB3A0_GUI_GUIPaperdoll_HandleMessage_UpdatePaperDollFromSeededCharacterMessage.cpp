// Candidate for 0x007BB3A0 GUI::GUIPaperdoll::HandleMessage_UpdatePaperDollFromSeededCharacterMessage.

class Stub {
public:
    void* GetAddress_0xC();
    float GetFloat_0xC();
    unsigned char GetByte_0xC();
};

namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
    int pad[7];
};
}

void* __cdecl __RTDynamicCast(void* inptr, long vfDelta, void* srcType, void* targetType, void* isReference);

namespace Messages {
class Message {
public:
    virtual ~Message();
};
}

class CharGenSelectRaceMessage : public Messages::Message {
public:
    CharGenSelectRaceMessage();
    int field_0x4;
    int field_0x8;
    int field_0xC;
    int field_0x10;
};

class CharGenSelectGenderMessage : public Messages::Message {
public:
    CharGenSelectGenderMessage();
    int field_0x4;
    int field_0x8;
    int field_0xC;
    int field_0x10;
};

class CharGenSelectClassMessage : public Messages::Message {
public:
    CharGenSelectClassMessage();
    int field_0x4;
    int field_0x8;
    int field_0xC;
    int field_0x10;
};

class CharGenSelectBackgroundMessage : public Messages::Message {
public:
    CharGenSelectBackgroundMessage();
    int field_0x4;
    int field_0x8;
    int field_0xC;
    int field_0x10;
};

namespace SmartData {
class Attribute {
public:
    int Get();
};
class AttributeF {
public:
    int pad[4];
};
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    int pad0;
    T* first;
    T* last;
    T* At(unsigned int index);
    unsigned int size() const { return first == 0 ? 0 : last - first; }
};
}

namespace ECResMan {
class ResMan {
public:
    void AddSource(std::wstring* name, unsigned char flag, unsigned int size, unsigned int a, int* p, unsigned int b, unsigned int c);
    bool ReleaseSource(std::wstring* name);
};
ResMan* __cdecl Manager();
}

class IGUISystem {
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
    virtual void* vf24(int x);
};

class CClientExoApp {
public:
    int pad0[0x158 / 4];
    IGUISystem* guiSystem;
};
extern CClientExoApp* g_clientExoApp;

namespace GUI {
class GUIScene {
public:
    static char typeinfo;
};

class GUIPaperdoll;

class GUICharGen {
public:
    static char typeinfo;
    int pad0[0x110 / 4];
    GUIPaperdoll* paperdoll110;
    bool HandleMessage_CharGenSelectGenderMessage(int* msg);
    bool HandleMessage_CharGenSelectRaceMessage(int* msg);
    bool HandleMessage_CharGenSelectClassMessage(int* msg);
    bool HandleMessage_CharGenSelectBackgroundMessage(int* msg);
};

class GUIPaperdoll {
public:
    class CharData {
    public:
        CharData();
        ~CharData();
        char pad0[0x58];
        int field58;
        char pad1[0x68 - 0x5c];
        int field68;
        char pad2[0x78 - 0x6c];
        int field78;
        char pad3[0x88 - 0x7c];
        int field88;
        char pad4[0x114 - 0x8c];
        int field114;
        char pad5[0x130 - 0x118];
        int field130;
        char pad6[0x158 - 0x134];
    };

    int pad0[0x58 / 4];
    void* unk58;
    int pad1[(0x100 - 0x5c) / 4];

    static void ReadCharFile(void* addr, CharData* out);
    void LoadHeadFromCharFile(void* addr);
    void SetPortraitLookUpDown(float value);
    void SetPortraitTurnLeftRight(float value);
    void SetPortraitCameraDistance(float value);
    void SetPortraitMoveLeftRight(float value);
    void SetPortraitMoveUpDown(float value);
    void SetPortraitBackground(float value);
    void SetPortraitExpression(float value);
    void SavePortraitSettingsToPlayerChar();
    bool HandleMessage_UpdatePaperDollFromSeededCharacterMessage(void* msg);
};
}

// FUNCTION: 0x007BB3A0
bool GUI::GUIPaperdoll::HandleMessage_UpdatePaperDollFromSeededCharacterMessage(void* msg)
{
    ECBase::ECDynArray<GUIPaperdoll::CharData*>* seeded =
        (ECBase::ECDynArray<GUIPaperdoll::CharData*>*)((Stub*)((char*)this + 0x100))->GetAddress_0xC();
    GUICharGen* cg;
    if (((unsigned int*)msg)[1] < seeded->size()) {
        IGUISystem* gs = g_clientExoApp->guiSystem;
        cg = (GUICharGen*)__RTDynamicCast(
            gs->vf24(1), 0, &GUI::GUIScene::typeinfo,
            &GUI::GUICharGen::typeinfo, 0);
        if (cg != 0 && cg->paperdoll110 != 0) {
            GUIPaperdoll::CharData charData;
            {
                std::wstring name(L"SEEDEDCHARACTERS:");
                ECResMan::Manager()->AddSource(&name, 0, 40000, 0, 0, 1, 0);
            }
            GUIPaperdoll::ReadCharFile(((Stub*)&(*seeded->At(((unsigned int*)msg)[1]))->field130)->GetAddress_0xC(), &charData);
            CharGenSelectGenderMessage gender;
            gender.field_0xC = ((Stub*)&charData.field58)->GetByte_0xC();
            GUIPaperdoll* p = cg->paperdoll110;
            void* q = p->unk58;
            gender.field_0x4 = ((SmartData::Attribute*)((char*)q + 4))->Get();
            gender.field_0x8 = 0;
            gender.field_0x10 = 0;
            cg->HandleMessage_CharGenSelectGenderMessage((int*)&gender);

            CharGenSelectRaceMessage race;
            p = cg->paperdoll110;
            q = p->unk58;
            race.field_0x4 = ((SmartData::Attribute*)((char*)q + 4))->Get();
            race.field_0xC = ((SmartData::Attribute*)&charData.field68)->Get();
            race.field_0x8 = 0;
            race.field_0x10 = 0;
            cg->HandleMessage_CharGenSelectRaceMessage((int*)&race);

            CharGenSelectClassMessage cls;
            p = cg->paperdoll110;
            q = p->unk58;
            cls.field_0x4 = ((SmartData::Attribute*)((char*)q + 4))->Get();
            cls.field_0xC = ((SmartData::Attribute*)&charData.field78)->Get();
            cls.field_0x8 = 0;
            cls.field_0x10 = 0;
            cg->HandleMessage_CharGenSelectClassMessage((int*)&cls);

            CharGenSelectBackgroundMessage bg;
            p = cg->paperdoll110;
            q = p->unk58;
            bg.field_0x4 = ((SmartData::Attribute*)((char*)q + 4))->Get();
            bg.field_0xC = ((SmartData::Attribute*)&charData.field88)->Get();
            bg.field_0x8 = 0;
            bg.field_0x10 = 1;
            cg->HandleMessage_CharGenSelectBackgroundMessage((int*)&bg);

            GUIPaperdoll* pd = cg->paperdoll110;
            pd->LoadHeadFromCharFile(
                ((Stub*)&(*seeded->At(((unsigned int*)msg)[1]))->field130)->GetAddress_0xC());

            ECBase::ECDynArray<SmartData::AttributeF>* attrs =
                (ECBase::ECDynArray<SmartData::AttributeF>*)((Stub*)&charData.field114)->GetAddress_0xC();
            if (attrs->first != 0 && attrs->size() >= 7) {
                this->SetPortraitLookUpDown(((Stub*)((ECBase::ECDynArray<SmartData::AttributeF>*)
                    ((Stub*)&(*seeded->At(((unsigned int*)msg)[1]))->field114)->GetAddress_0xC())->At(0))->GetFloat_0xC());
                this->SetPortraitTurnLeftRight(((Stub*)((ECBase::ECDynArray<SmartData::AttributeF>*)
                    ((Stub*)&(*seeded->At(((unsigned int*)msg)[1]))->field114)->GetAddress_0xC())->At(1))->GetFloat_0xC());
                this->SetPortraitCameraDistance(((Stub*)((ECBase::ECDynArray<SmartData::AttributeF>*)
                    ((Stub*)&(*seeded->At(((unsigned int*)msg)[1]))->field114)->GetAddress_0xC())->At(2))->GetFloat_0xC());
                this->SetPortraitMoveLeftRight(((Stub*)((ECBase::ECDynArray<SmartData::AttributeF>*)
                    ((Stub*)&(*seeded->At(((unsigned int*)msg)[1]))->field114)->GetAddress_0xC())->At(3))->GetFloat_0xC());
                this->SetPortraitMoveUpDown(((Stub*)((ECBase::ECDynArray<SmartData::AttributeF>*)
                    ((Stub*)&(*seeded->At(((unsigned int*)msg)[1]))->field114)->GetAddress_0xC())->At(4))->GetFloat_0xC());
                this->SetPortraitBackground(((Stub*)((ECBase::ECDynArray<SmartData::AttributeF>*)
                    ((Stub*)&(*seeded->At(((unsigned int*)msg)[1]))->field114)->GetAddress_0xC())->At(5))->GetFloat_0xC());
                this->SetPortraitExpression(((Stub*)((ECBase::ECDynArray<SmartData::AttributeF>*)
                    ((Stub*)&(*seeded->At(((unsigned int*)msg)[1]))->field114)->GetAddress_0xC())->At(6))->GetFloat_0xC());
                this->SavePortraitSettingsToPlayerChar();
            }
            {
                std::wstring name(L"SEEDEDCHARACTERS:");
                ECResMan::Manager()->ReleaseSource(&name);
            }
            return true;
        }
    }
    return false;
}

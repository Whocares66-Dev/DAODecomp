#include "../../include/CKeyboardLCD.h"

int _vswprintf_s(wchar_t* buffer, size_t sizeOfBuffer, const wchar_t* format, va_list argptr);

class CreatureProperty { public:
virtual void vf00(); virtual ~CreatureProperty(); virtual void* Clone(void*); virtual float GetTotal();
virtual void SetBase(float); virtual float GetBase(); virtual float GetModifier(); virtual void AddModifier(float); virtual void SetModifier(float); virtual float GetCurrent();
};

class EclipseGame {
public:
    static EclipseGame* Get();
    char pad0[0xc8];
    char* unkC8;
};

void __cdecl operator_delete(void* p);

void* __cdecl operator_new(unsigned int size);

namespace SmartData {
template <class T>
class Attribute {
public:
    int pad0[3];
    T value;
    T* Get();
};
}

namespace SmartData {
template <class T>
T* Attribute<T>::Get() { return &value; }
}

namespace ECBase {
template <class T>
class ECDynArray {
public:
    virtual void vf00();
    T* begin;
    T* end;
    int unkC;
    static T s_default;
    unsigned int size() const { return begin == 0 ? 0 : (unsigned int)(end - begin); }
    T& operator[](unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(begin + n);
    }
    __forceinline T* Ptr(unsigned int index) {
        if (index < size())
            return &(*this)[index];
        return &s_default;
    }
};
}

typedef ECBase::ECDynArray<CreatureProperty*> PropArray;

class CreatureProperties : public PropArray {
public:
    __forceinline float GetTotal(unsigned int id);
    __forceinline float GetCurrent(unsigned int id);
    CreatureProperty** GetProperty(unsigned int index);
    PropArray heroicProperties;
    bool dirty;
    static PropArray s_partyProperties;
};

__forceinline float CreatureProperties::GetTotal(unsigned int id)
{
    if (id < 1000 && id < size() && *Ptr(id)) {
        return (*GetProperty(id))->GetTotal();
    } else if (id >= 1000 && id < 2000 && id - 1000 < heroicProperties.size() && *((CreatureProperties*)&heroicProperties)->GetProperty(id - 1000)) {
        return (*((CreatureProperties*)&heroicProperties)->GetProperty(id - 1000))->GetTotal();
    } else if (id >= 2000 && id - 2000 < s_partyProperties.size() && *s_partyProperties.Ptr(id - 2000)) {
        return (*((CreatureProperties*)&s_partyProperties)->GetProperty(id - 2000))->GetTotal();
    }
    return 0.0f;
}

__forceinline float CreatureProperties::GetCurrent(unsigned int id)
{
    if (id < 1000 && id < size() && *Ptr(id)) {
        return (*GetProperty(id))->GetCurrent();
    } else if (id >= 1000 && id < 2000 && id - 1000 < heroicProperties.size() && *((CreatureProperties*)&heroicProperties)->GetProperty(id - 1000)) {
        return (*((CreatureProperties*)&heroicProperties)->GetProperty(id - 1000))->GetCurrent();
    } else if (id >= 2000 && id - 2000 < s_partyProperties.size() && *s_partyProperties.Ptr(id - 2000)) {
        return (*((CreatureProperties*)&s_partyProperties)->GetProperty(id - 2000))->GetCurrent();
    }
    return 0.0f;
}

class CCCreatureStats { public: char pad0[0x190]; CreatureProperties properties; };

class CCCreature { public:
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
virtual void vf54();
virtual void vf58();
virtual void vf5C();
virtual void vf60();
virtual void vf64();
virtual void vf68();
virtual void vf6C();
virtual void vf70();
virtual void vf74();
virtual void vf78();
virtual void vf7C();
virtual void vf80();
virtual void vf84();
virtual void vf88();
virtual void vf8C();
virtual void vf90();
virtual void vf94();
virtual void vf98();
virtual void vf9C();
virtual void vfA0();
virtual void vfA4();
virtual void vfA8();
virtual void vfAC();
virtual void vfB0();
virtual void vfB4();
virtual void vfB8();
virtual void vfBC();
virtual void vfC0();
virtual void vfC4();
virtual void vfC8();
virtual void vfCC();
virtual void vfD0();
virtual void vfD4();
virtual void vfD8();
virtual void vfDC();
virtual void vfE0();
virtual void vfE4();
virtual void vfE8();
virtual void vfEC();
virtual void vfF0();
virtual void vfF4();
virtual void vfF8();
virtual void vfFC();
virtual void vf100();
virtual void vf104();
virtual void vf108();
virtual void vf10C();
virtual void vf110();
virtual void vf114();
virtual void vf118();
virtual void vf11C();
virtual int GetHealth();
virtual void vf124();
virtual int GetMaxHealth();
int pad4[0xd0 / 4]; SmartData::Attribute<LocString> name; CCCreatureStats* GetStats();
};

class CClientExoApp { public: int GetControlledCreatureId(); CCCreature* GetCreatureById(unsigned int id); };

extern CClientExoApp* g_clientExoApp;

struct PartyVec { int unk0; int begin; int end; };

class Core { public: template<class T> void* VectorAt(unsigned int index); };

__forceinline const wchar_t* NameText(LocString* name) {
    std::wstring* str = name->GetText();
    if (str->cap >= 8) return *(wchar_t**)str->buf;
    return str->buf;
}

extern int DAT_00adef14;

// From src/App/0x006C9760_CKeyboardLCD_CKeyboardLCD.cpp
// FUNCTION: 0x006C9760
CKeyboardLCD::CKeyboardLCD()
{
    unk14 = 0.0f;
    unk4 = 0;
    unk24 = 0;
    unk28 = 0;
    unk2C = 0;
}

// From src/App/0x006C9780_CKeyboardLCD_CKeyboardLCD.cpp
// FUNCTION: 0x006C9780
CKeyboardLCD::~CKeyboardLCD()
{
    DeleteObject((HGDIOBJ)unk24);
    DeleteObject((HGDIOBJ)unk28);
    DeleteObject((HGDIOBJ)unk2C);
}

// From src/App/0x006C97B0_CKeyboardLCD_Refresh.cpp
// FUNCTION: 0x006C97B0
void CKeyboardLCD::Refresh()
{
    if (unk4 != 0) {
        unk4->FUN_008978D0(0);
        unk4->FUN_00897960();
        return;
    }
}

// From src/App/0x006C97D0_CKeyboardLCD_FormatText.cpp
// FUNCTION: 0x006C97D0
void CKeyboardLCD::FormatText(wchar_t* buffer, const wchar_t* format, ...)
{
    va_list args;
    va_start(args, format);
    _vswprintf_s(buffer, 0x100, format, args);
}

// From src/App/0x006C97F0_CKeyboardLCD_Initialize.cpp
// FUNCTION: 0x006C97F0
void CKeyboardLCD::Initialize()
{
    CEzLcd* old = unk4;
    if (old != 0) {
        delete old;
        unk4 = 0;
    }
    unk4 = new CEzLcd();
    if (unk4 == 0) {
        return;
    }
    LocString local(0x295d5);
    void* t = local.GetText();
    int iVar4;
    if (*(unsigned int*)((char*)t + 0x18) >= 8) {
        iVar4 = *(int*)((char*)t + 4);
    } else {
        iVar4 = (int)t + 4;
    }
    iVar4 = unk4->Initialize(iVar4, 0, 0, 0, 0xa0, 0x2b);
    if (iVar4 == 0 && (unk4->FUN_008974F0(1), unk4->IsConnected())) {
            unk4->SetAsLCDForegroundApp(1);
            EclipseGame* g = EclipseGame::Get();
            HINSTANCE hInstance = *(HINSTANCE*)(*(int*)((char*)g + 0xc8) + 0x44);
            unk4->ModifyControlsOnPage(0);
            unk2C = (int)LoadBitmapW(hInstance, (LPCWSTR)0x70);
            unk20 = unk4->AddBitmap();
            unk4->SetBitmap(unk20, unk2C);
            unk4->SetOrigin(unk20, 0, 0);
            unk4->AddNewPage();
            unk4->ModifyControlsOnPage(1);
            unk8 = unk4->AddText(1, 2, 0, 0xa0);
            unk4->SetOrigin(unk8, 0, 0);
            unkC = unk4->AddText(1, 0, 0, 0x3e);
            unk4->SetOrigin(unkC, 0x12, 0x16);
            unk10 = unk4->AddText(1, 0, 0, 0x3e);
            unk4->SetOrigin(unk10, 0x62, 0x16);
            unk24 = (int)LoadBitmapW(hInstance, (LPCWSTR)0x67);
            unk28 = (int)LoadBitmapW(hInstance, (LPCWSTR)0x6f);
            unk18 = unk4->AddBitmap();
            unk4->SetOrigin(unk18, 0, 0x12);
            unk1C = unk4->AddBitmap();
            unk4->SetOrigin(unk1C, 0x50, 0x12);
            Refresh();
    } else {
        if (unk4 != 0) delete unk4;
        unk4 = 0;
    }
}

// From src/App/0x006C9A50_CKeyboardLCD_UpdateCharacterInfo.cpp
// FUNCTION: 0x006C9A50
void CKeyboardLCD::UpdateCharacterInfo(void* party, float dt, unsigned char force)
{
    CCCreature* c;
    unsigned id;
    float local_20c;
    float fStack_208;
    wchar_t buf[256];
    int index;

    if (unk4 == 0) return;
    local_20c = dt + unk14;
    unk14 = local_20c;
    if (!(local_20c > 0.10000000149011612) && force == 0) return;
    unk14 = 0.0f;
    if (party == 0) return;
    if (g_clientExoApp == 0) id = 0xffffffff;
    else id = g_clientExoApp->GetControlledCreatureId();
    PartyVec* vec = (PartyVec*)((char*)party + 0x234);
    if (unk4->ButtonIsPressed(0)) index = 0;
    else if (unk4->ButtonIsPressed(1)) index = 1;
    else if (unk4->ButtonIsPressed(2)) index = 2;
    else if (unk4->ButtonIsPressed(3)) index = 3;
    else goto LAB_skip;
    {
        int cnt = (vec->begin == 0) ? 0 : ((vec->end - vec->begin) >> 2);
        if (index < cnt) {
            id = *(unsigned*)((Core*)vec)->VectorAt<unsigned>(index);
        }
    }
LAB_skip:
    c = g_clientExoApp->GetCreatureById(id);
    if (c != 0) {
        FormatText(buf, L"%ls", NameText(c->name.Get()));
        unk4->SetText(unk8, (int)NameText(c->name.Get()));
        FormatText(buf, L"%d/%d",
            c->GetHealth(),
            c->GetMaxHealth());
        unk4->SetText(unkC, (int)buf);
        fStack_208 = c->GetStats()->properties.GetTotal(8);
        local_20c = c->GetStats()->properties.GetCurrent(8);
        FormatText(buf, L"%d/%d", (int)local_20c, (int)fStack_208);
        unk4->SetText(unk10, (int)buf);
        unk4->SetVisible(unk1C, 1);
        unk4->SetVisible(unk18, 1);
    }
    unk4->Update();
}

// From src/App/0x006C9D00_CKeyboardLCD_ShowLoading.cpp
// FUNCTION: 0x006C9D00
void CKeyboardLCD::ShowLoading()
{
    if (unk4 != 0) {
        unk4->FUN_008978D0(1);
        LocString name(0x52153);
        void* t = name.GetText();
        int iVar3;
        if (*(unsigned int*)((char*)t + 0x18) >= 8) {
            iVar3 = *(int*)((char*)t + 4);
        } else {
            iVar3 = (int)t + 4;
        }
        wchar_t buf[256];
        FormatText(buf, L"%ls...", iVar3);
        unk4->FUN_00897440(unk8, buf);
        unk4->FUN_00897440(unkC, &DAT_00adef14);
        unk4->FUN_00897440(unk10, &DAT_00adef14);
        unk4->FUN_00897460(unk1C, unk28);
        unk4->FUN_00897460(unk18, unk24);
        unk4->FUN_008974A0(unk1C, 0);
        unk4->FUN_008974A0(unk18, 0);
        unk4->FUN_00897960();
    }
}

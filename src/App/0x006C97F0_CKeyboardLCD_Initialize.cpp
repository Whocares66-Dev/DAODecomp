#include <windows.h>

namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    char data[0x1c];
};
}

class LocString {
public:
    LocString(unsigned int stringId);
    void* GetText();
    unsigned char resolved;
    char pad0[3];
    unsigned int stringId;
    std::wstring text;
    unsigned char tlkFlag;
    unsigned char hasText;
    unsigned char isLiteral;
};

class CEzLcd {
public:
    char pad0[0x33c];
    ~CEzLcd();
    CEzLcd();
    void FUN_008974F0(int a);
    int IsConnected();
    void SetAsLCDForegroundApp(int a);
    void ModifyControlsOnPage(int a);
    int AddBitmap();
    void SetBitmap(int a, int b);
    void SetOrigin(int a, int b, int c);
    void AddNewPage();
    int AddText(int a, int b, int c, int d);
    int Initialize(int a, int b, int c, int d, int e, int f);
};

class EclipseGame {
public:
    static EclipseGame* Get();
    char pad0[0xc8];
    char* unkC8;
};

class CKeyboardLCD {
public:
    virtual ~CKeyboardLCD();
    CEzLcd* unk4;
    int unk8;
    int unkC;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    int unk20;
    int unk24;
    int unk28;
    int unk2C;
    void Initialize();
    void Refresh();
};

void __cdecl operator_delete(void* p);
void* __cdecl operator_new(unsigned int size);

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

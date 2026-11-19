#include <windows.h>

namespace std {
class wstring {
public:
    wchar_t buf[8];
    int pad[3];
    wstring(const wchar_t* s);
    ~wstring();
};
}

class LocString {
public:
    int unk0;
    int unk4;
    std::wstring text;
    int unk20;
    LocString(unsigned int stringId);
    unsigned char EnsureResolved();
    void* GetText();
    ~LocString() {}
};

class UnkC8Object {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void* vf10();
};

class EclipseGame {
public:
    char pad0[0xc8];
    UnkC8Object* unkC8;
    static EclipseGame* Get();
};

class CTlkTable {
public:
    int pad[13];
    CTlkTable();
    bool LoadTables(void* name);
    static void CreateGlobal();
};

extern CTlkTable* g_tlkTable;

// FUNCTION: 0x005D64E0
void CTlkTable::CreateGlobal()
{
    g_tlkTable = new CTlkTable();
    {
        std::wstring core(L"Core");
        g_tlkTable->LoadTables(&core);
    }
    if (EclipseGame::Get() != 0) {
        UnkC8Object* obj = EclipseGame::Get()->unkC8;
        if (obj != 0) {
            LocString s(0x63788);
            if (s.EnsureResolved() != 0) {
                char* txt = (char*)s.GetText();
                const wchar_t* lp;
                if (*(unsigned int*)(txt + 0x18) >= 8) {
                    lp = *(const wchar_t**)(txt + 4);
                } else {
                    lp = (const wchar_t*)(txt + 4);
                }
                SetWindowTextW((HWND)obj->vf10(), lp);
            }
        }
    }
}

namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
    union {
        wchar_t buf[8];
        wchar_t* ptr;
    };
    unsigned int size;
    unsigned int capacity;
    unsigned int unk18;
};
}

class GuiSystem;

class CClientExoApp {
public:
    char pad0[0x158];
    GuiSystem* guiSystem;
};

extern CClientExoApp* g_clientExoApp;

class GameMode {
public:
    virtual void UpdateCursorShape(float dt);
};

// FUNCTION: 0x00694800
void GameMode::UpdateCursorShape(float dt)
{
    int pad;
    std::wstring s(L"");
    GuiSystem* gui = g_clientExoApp->guiSystem;
    typedef void (__thiscall *VFn)(void*, std::wstring*);
    ((VFn)(*(void***)gui)[68])(gui, &s);
}

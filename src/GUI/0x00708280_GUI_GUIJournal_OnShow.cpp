namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
    void operator=(const wstring& s);
};
}

namespace GUI {

class GUIScene {
public:
    virtual void* GetClassInfo();
    virtual void Close();
    void OnShow();
};

class Stub {
public:
    int unk0;
    void* GetAddress_0xC();
};

class GUIJournal : public GUIScene {
public:
    void OnShow();

    char pad0[0xc0 - 4];
    Stub s0c0;
    char pad1[0xe8 - 0xc4];
    Stub s0e8;
    char pad2[0x120 - 0xec];
    Stub s120;
    char pad3[0x148 - 0x124];
    Stub s148;
    char pad4[0x170 - 0x14c];
    Stub s170;
    char pad5[0x198 - 0x174];
    Stub s198;
    char pad6[0x1c0 - 0x19c];
    Stub s1c0;
    char pad7[0x1e8 - 0x1c4];
    Stub s1e8;
    char pad8[0x210 - 0x1ec];
    Stub s210;
    char pad9[0x238 - 0x214];
    Stub s238;
    char pad10[0x280 - 0x23c];
};

}

class Journal {
public:
    std::wstring* GetPlotGroup(void* id);
    int GetCodexGroup(void* id);
};

class ScriptBackend {
public:
    void ForScript_IntToString(int v);
};

class CClientExoApp {
public:
    Journal* GetJournal();
};

extern CClientExoApp* g_clientExoApp;

// FUNCTION: 0x00708280
void GUI::GUIJournal::OnShow()
{
    Journal* j = g_clientExoApp->GetJournal();
    if (j != 0) {
        std::wstring* p = j->GetPlotGroup(s0c0.GetAddress_0xC());
        ((std::wstring*)s0e8.GetAddress_0xC())->operator=(*p);
        int c = j->GetCodexGroup(s120.GetAddress_0xC());
        ((ScriptBackend*)s148.GetAddress_0xC())->ForScript_IntToString(c);
        p = j->GetPlotGroup(s170.GetAddress_0xC());
        ((std::wstring*)s198.GetAddress_0xC())->operator=(*p);
        p = j->GetPlotGroup(s1c0.GetAddress_0xC());
        ((std::wstring*)s1e8.GetAddress_0xC())->operator=(*p);
        int v = j->GetCodexGroup(s210.GetAddress_0xC());
        *(int*)s238.GetAddress_0xC() = v;
    }
    GUIScene::OnShow();
}

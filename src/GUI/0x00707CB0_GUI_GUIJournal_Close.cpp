namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace GUI {

struct ClassNode {
    int unk0;
    void* parent;
};

class GUIScene {
public:
    virtual void* GetClassInfo();
    virtual void Close();
};

// Stand-in for the member objects' common vtable: slots 0..20 are unnamed.
class PRCSubBase {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V20();
};

class PRCSub : public PRCSubBase {
public:
    virtual void SetContent(const void* p);
};

class GUIJournal : public GUIScene {
public:
    static ClassNode s_classInfo;
    GUIJournal(const GUIJournal& other);
    virtual void* GetClassInfo();
    void GoToJournalPRCTab(void* contentId);
    void GoToCodex(void* codex);
    void GoToQuest(void* quest, void* completed);
    void* Clone();
    virtual void Close();

    char pad0[0xc0 - 4];
    PRCSub m_c0;
    char pad1[0x110 - 0xc4];
    PRCSub m_110;
    char pad2[0x120 - 0x114];
    PRCSub m_120;
    char pad3[0x248 - 0x124];
    PRCSub m_248;
    char pad4[0x258 - 0x24c];
    PRCSub m_258;
    char pad5[0x280 - 0x25c];
};

}

// FUNCTION: 0x00707CB0
void GUI::GUIJournal::Close()
{
    GUIScene::Close();
    {
        std::wstring a(L"");
        m_120.SetContent(&a);
    }
    {
        std::wstring b(L"");
        m_c0.SetContent(&b);
    }
    {
        std::wstring c(L"");
        m_258.SetContent(&c);
    }
}

// Candidate for 0x007355D0 GUI::GUICharGen::Close.

namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace Messages {
class Observer {
public:
    virtual void o0();
    void StopObservingAll();
};
}

class IUnk150 : public Messages::Observer {
public:
    virtual void o1();
    virtual void Delete(int flags);
};

namespace SmartData {
class TokenSub {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual unsigned int Hash(std::wstring& name);
};

class TokenManager {
public:
    int pad0;
    TokenSub sub4;
    static TokenManager* Get();
    void ClearObject(unsigned int hash);
};
}

class CCCreature {
public:
    bool UpdatePortrait();
};

class CClientExoApp {
public:
    int GetCreatureById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

namespace GUI {

// keeps its own GUIPaperdoll: C2039 'Delete' : is not a member of 'GUI::GUIPaperdoll'
class GUIPaperdoll {
public:
    virtual void p0();
    virtual void p1();
    virtual void p2();
    virtual void p3();
    virtual void Delete(int flags);
    void Shutdown();
    void BindToMovie(void* movie);
    void UnregisterToken();
};

class GUIScene {
public:
    void Close();
};

class GUICharGen : public GUIScene {
public:
    int pad0[0x30];
    int unkC0;
    int pad1[(0x110 - 0xC4) / 4];
    GUIPaperdoll* paperdoll110;
    int pad2[(0x150 - 0x114) / 4];
    IUnk150* unk150;
    void Close();
};

}

// FUNCTION: 0x007355D0
void GUI::GUICharGen::Close()
{
    GUIScene::Close();
    if (unk150 != 0) {
        unk150->StopObservingAll();
        if (unk150 != 0) {
            unk150->Delete(1);
        }
        unk150 = 0;
    }
    if (paperdoll110 != 0) {
        paperdoll110->Shutdown();
        paperdoll110->BindToMovie(0);
        paperdoll110->UnregisterToken();
        if (paperdoll110 != 0) {
            paperdoll110->Delete(1);
        }
        paperdoll110 = 0;
    }
    {
        std::wstring name(L"CharGenCreature");
        SmartData::TokenManager* tm = SmartData::TokenManager::Get();
        unsigned int h = tm->sub4.Hash(name);
        tm->ClearObject(h);
    }
    CCCreature* c = (CCCreature*)g_clientExoApp->GetCreatureById(unkC0);
    if (c != 0) {
        c->UpdatePortrait();
    }
}

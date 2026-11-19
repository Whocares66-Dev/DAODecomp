// Candidate for 0x007354D0 GUI::GUICharGen::OnShow.

class CCCreature {
public:
    char pad0[0x7b4];
    bool modelBuildAllowed;
    bool ReleasePortrait();
};

class CClientExoApp {
public:
    CCCreature* GetCreatureById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;

namespace GUI {

class IPaperdollLister {
public:
    virtual ~IPaperdollLister();
    virtual void OnPaperdollChanged() = 0;
};

// keeps its own GUIPaperdoll: C2661 'GUI::GUIPaperdoll::GUIPaperdoll' : no overloaded function takes 2 arguments
class GUIPaperdoll {
public:
    GUIPaperdoll(int a, int b);
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void unkVf8();
    virtual void unkVfC();
    virtual ~GUIPaperdoll();
    char pad0[0x2d0 - 4];
    IPaperdollLister* lister2d0;
    char pad1[0x320 - 0x2d4];
    void RegisterTokens();
    void SetMode(int mode);
    void SetCreature(CCCreature* c, bool a, bool b, int d);
};

class GUIScene {
public:
    virtual void Vf0();
    void OnShow();
};

class GUICharGenBase : public GUIScene {
public:
    char pad0[0xc0 - 4];
    int unkC0;
};

class GUICharGen : public GUICharGenBase, public IPaperdollLister {
public:
    char pad1[0x110 - 0xc8];
    GUIPaperdoll* paperdoll110;
    void OnShow();
};

}

// FUNCTION: 0x007354D0
void GUI::GUICharGen::OnShow()
{
    if (paperdoll110 != 0) {
        delete paperdoll110;
        paperdoll110 = 0;
    }
    paperdoll110 = new GUIPaperdoll(-1, -1);
    paperdoll110->RegisterTokens();
    paperdoll110->unkVf8();
    paperdoll110->lister2d0 = (IPaperdollLister*)this;
    GUIScene::OnShow();
    paperdoll110->SetMode(1);
    CCCreature* c = g_clientExoApp->GetCreatureById(unkC0);
    if (c != 0) {
        c->ReleasePortrait();
        c->modelBuildAllowed = false;
        paperdoll110->SetCreature(c, true, true, 0);
    }
}

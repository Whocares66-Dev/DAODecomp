#include <windows.h>

typedef void* unk_ptr;

namespace ECBase {
template<class T> class ECDynArray {
public:
    void DeleteAllVirtual(unsigned char freeStorage);
};
}

struct TreeNode {
    TreeNode* left;
    TreeNode* parent;
    TreeNode* right;
};

namespace std {
template<class K, class V> struct map {
    int pad0;
    TreeNode* head;
    unsigned int size;
    void _Erase(TreeNode* node);
};
}

namespace SmartData {
class SmartObject {
public:
};
}

namespace GUI {
class GUIPaperdoll;

class GUIPaperdoll : public SmartData::SmartObject {
public:
    static void Shutdown();
    void RemovePaperCreature();
};
}

class GUIPaperdollObj {
public:
    char pad0[0x110];
    GUI::GUIPaperdoll* paperdoll;
};

class GUISystem {
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7();
    virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23();
    virtual GUIPaperdollObj* GetPanel(int which);
};

class CClientExoApp {
public:
    char pad0[0x158];
    GUISystem* guiSystem;
};

extern CClientExoApp* g_clientExoApp;
extern ECBase::ECDynArray<unk_ptr> g_paperdollCreatures;
extern std::map<unsigned int, int> g_paperdollHeadMorphByCreature;

namespace CharGen {
void __cdecl ReleaseRims();
}

// FUNCTION: 0x007BC7B0
void GUI::GUIPaperdoll::Shutdown()
{
    GUISystem* gs = g_clientExoApp->guiSystem;
    if (gs != 0) {
        GUIPaperdollObj* p = gs->GetPanel(1);
        if (p != 0 && p->paperdoll != 0) {
            p->paperdoll->RemovePaperCreature();
        }
    }
    g_paperdollCreatures.DeleteAllVirtual(0);
    g_paperdollHeadMorphByCreature._Erase(g_paperdollHeadMorphByCreature.head->parent);
    g_paperdollHeadMorphByCreature.head->parent = g_paperdollHeadMorphByCreature.head;
    g_paperdollHeadMorphByCreature.size = 0;
    g_paperdollHeadMorphByCreature.head->left = g_paperdollHeadMorphByCreature.head;
    g_paperdollHeadMorphByCreature.head->right = g_paperdollHeadMorphByCreature.head;
    CharGen::ReleaseRims();
}

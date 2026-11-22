#include <windows.h>
#include "Graphics/ISceneInstance.h"  // verified class header (tools/adopt.py)

class CCObject {
public:
    virtual void vf0(int flags);
    virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4();
    virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8();
    virtual void d9(); virtual void d10(); virtual void d11(); virtual void d12();
    virtual void d13(); virtual void d14(); virtual void d15(); virtual void d16();
    virtual void d17(); virtual void d18(); virtual void d19(); virtual void d20();
    virtual void d21(); virtual void d22(); virtual void d23(); virtual void d24();
    virtual void d25(); virtual void d26(); virtual void d27(); virtual void d28();
    virtual void d29(); virtual void d30(); virtual void d31(); virtual void d32();
    virtual void d33(); virtual void d34(); virtual void d35(); virtual void d36();
    virtual void d37(); virtual void d38(); virtual void d39(); virtual void d40();
    virtual void d41(); virtual void d42(); virtual void d43(); virtual void d44();
    virtual void d45(); virtual void d46(); virtual void d47(); virtual void d48();
    virtual void d49(); virtual void d50(); virtual void d51(); virtual void d52();
    virtual void d53(); virtual void d54(); virtual void d55(); virtual void d56();
    virtual void d57(); virtual void d58(); virtual void d59(); virtual void d60();
    virtual void d61(); virtual void d62(); virtual void d63(); virtual void d64();
    virtual void d65();
    virtual void vf108();
    unsigned char HasAnimationModel();
};

namespace SmartData {
class Attribute {
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7();
    virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20();
    virtual void vf54(int flags);
    CCObject* Get();
};
}

class Anim30c {
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void vf10(int flags);
};

class VObj {
public:
    virtual void vf0(int flags);
};

namespace Multithreading {
template<> class SynchSafePointer<int> {
public:
    void MakeWeak();
    int* target;
    void* unk4;
};
}


namespace Eclipse {
class IGraphicsInternal {
public:
    void RemoveOffscreenScene(void* scene);
};
}
extern Eclipse::IGraphicsInternal* g_graphics;

class EclipseGame {
public:
    static EclipseGame* Get();
    void DestroyScene(void* scene);
};

namespace Renderer {
class Renderer {
public:
    static void Destroy(void* obj);
};
}

class CCArea {
public:
    char pad0[0x45c];
    unsigned char sceneActive;
    void RestorePreviousActive();
};

class CCModule {
public:
    char pad0[0x388];
    CCArea* overrideArea;
};

class CClientExoApp {
public:
    CCModule* GetModule();
};
extern CClientExoApp* g_clientExoApp;

struct TreeNode {
    TreeNode* unk0;
    TreeNode* unk4;
    TreeNode* unk8;
};

namespace std {
struct _Tree {
    int unk0;
    TreeNode* head;
    unsigned size;
    void _Erase(void* node);
};
}

namespace Core {
class Core {
public:
    void VectorClear(unsigned char b);
    int unk0;
};
}

namespace GUI {
// keeps its own GUIPaperdoll: C2621 member 'GUI::GUIPaperdoll::attr' of union 'GUI::GUIPaperdoll::<unnamed-tag>' has copy constructor
class GUIPaperdoll {
public:
    GUIPaperdoll(int a, int b);
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void unkVf8();
    virtual void unkVfC();
    virtual ~GUIPaperdoll();
    char pad0[0x5c - 4];
    SmartData::Attribute attr5c;
    char pad3[0x6c - 0x60];
    unsigned char flag6C;
    VObj* obj70;
    VObj* obj74;
    char pad4[0x80 - 0x78];
    Renderer::Renderer* p80;
    Graphics::ISceneInstance* p84;
    int unk88;
    char pad5[0xdc - 0x8c];
    std::_Tree tree;
    char pad5b[0xf0 - 0xe8];
    Core::Core vec;
    char pad6[0x140 - 0xf4];
    int field140;
    char pad7[0x30c - 0x144];
    Anim30c* p30c;
    Multithreading::SynchSafePointer<int> field310;
    void Teardown();
};
}

// FUNCTION: 0x007B8D10
void GUI::GUIPaperdoll::Teardown()
{
    if (p30c != 0) {
        p30c->vf10(1);
        p30c = 0;
    }
    if (field310.target != 0) {
        field310.MakeWeak();
    }
    SmartData::Attribute* at = &attr5c;
    if (at->Get() != 0) {
        if (at->Get()->HasAnimationModel()) {
            at->Get()->vf108();
        }
        if (flag6C != 0) {
            CCObject* o = at->Get();
            if (o != 0) {
                o->vf0(1);
            }
        }
        at->vf54(0);
    }
    if (obj74 != 0) {
        if (p84 != 0) {
            p84->RemoveObject(obj74, false);
        }
        if (obj74 != 0) {
            obj74->vf0(1);
        }
        obj74 = 0;
    }
    if (obj70 != 0) {
        if (p84 != 0) {
            p84->RemoveObject(obj70, false);
        }
        if (obj70 != 0) {
            obj70->vf0(1);
        }
        obj70 = 0;
    }
    if (p84 != 0 && field140 != 1) {
        g_graphics->RemoveOffscreenScene(p84);
        EclipseGame::Get()->DestroyScene(p84);
    }
    p84 = 0;
    if (p80 != 0) {
        Renderer::Renderer::Destroy(p80);
        p80 = 0;
    }
    if (unk88 != 0) {
        unk88 = 0;
    }
    if (field140 == 1) {
        CCModule* m = g_clientExoApp->GetModule();
        if (m != 0) {
            m = g_clientExoApp->GetModule();
            if (m->overrideArea->sceneActive != 0) {
                g_clientExoApp->GetModule()->overrideArea->RestorePreviousActive();
            }
        }
    }
    std::_Tree* t = &tree;
    t->_Erase(t->head->unk4);
    t->head->unk4 = t->head;
    t->size = 0;
    t->head->unk0 = t->head;
    t->head->unk8 = t->head;
    vec.VectorClear(0);
}

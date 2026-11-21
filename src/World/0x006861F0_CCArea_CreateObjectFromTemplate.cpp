// Candidate for 0x006861F0 CCArea::CreateObjectFromTemplate.

#include "ResRef.h"  // verified class header (tools/adopt.py)
namespace std {
struct wstring {
    int pad[7];
    wstring(char* text);
    ~wstring();
};
}



class SpellRimSlots {
public:
    static void __cdecl WaitForTemplateRim(void* name);
};

class CCArea;
namespace Math { struct Vector4f; }

class CCObject {
public:
    virtual ~CCObject();
    virtual void vf1();  virtual void vf2();  virtual void vf3();  virtual void vf4();  virtual void vf5();
    virtual CCObject* vf6();  virtual void vf7();  virtual void vf8();  virtual void vf9();  virtual void vf10();
    virtual void vf11(); virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15();
    virtual void vf16(); virtual void vf17();
    virtual void vf18();
    virtual void vf19(); virtual void vf20(); virtual void vf21(); virtual void vf22(); virtual void vf23();
    virtual void vf24(); virtual void vf25(); virtual void vf26(); virtual void vf27(); virtual void vf28();
    virtual void vf29(); virtual void vf30(); virtual void vf31(); virtual void vf32(); virtual void vf33();
    virtual void vf34(); virtual void vf35(); virtual void vf36(); virtual void vf37(); virtual void vf38();
    virtual void vf39(); virtual void vf40(); virtual void vf41(); virtual void vf42(); virtual void vf43();
    virtual void vf44(); virtual void vf45(); virtual void vf46(); virtual void vf47(); virtual void vf48();
    virtual void vf49(); virtual void vf50(); virtual void vf51(); virtual void vf52(); virtual void vf53();
    virtual void vf54(); virtual void vf55(); virtual void vf56(); virtual void vf57(); virtual void vf58();
    virtual void vf59(); virtual void vf60(); virtual void vf61();
    virtual void SetLocation(CCArea* area, const Math::Vector4f* position, int zero);
    virtual void vf63(); virtual void vf64(); virtual void vf65(); virtual void vf66(); virtual void vf67();
    virtual void vf68(); virtual void vf69(); virtual void vf70(); virtual void vf71(); virtual void vf72();
    virtual void vf73(); virtual void vf74(); virtual void vf75(); virtual void vf76(); virtual void vf77();
    virtual void vf78(); virtual void vf79(); virtual void vf80(); virtual void vf81(); virtual void vf82();
    virtual void vf83(); virtual void vf84(); virtual void vf85();
    virtual void UpdateAILevel();

};

class CCCreature : public CCObject {
public:
    int pad0[(0xd20 - 4) / 4];
    CCCreature(int a, int b, int c);
    int LoadTemplateAndFinish(ResRef* resref, void* fields, void* tag);
};

class CCPlaceable : public CCObject {
public:
    int pad0[(0x6f0 - 4) / 4];
    CCPlaceable(int id);
    int InitFromTemplate(ResRef* a, int b, int c);
};

namespace Math {
__declspec(align(16)) struct Vector4f {
    float x;
    float y;
    float z;
    float w;
};
}

class CCArea {
public:
    CCObject* CreateObjectFromTemplate(int type, ResRef* templateRef, const Math::Vector4f* position);
    float GroundHeight(const Math::Vector4f* pos, void* a, void* b);
};

// FUNCTION: 0x006861F0
CCObject* CCArea::CreateObjectFromTemplate(int type, ResRef* templateRef, const Math::Vector4f* position)
{

    int ok;
    CCObject* r = 0;
    if (type != 6) {
        if (type == 10) {
            CCPlaceable* p = new CCPlaceable(-1);
            if (p) {
                ok = p->InitFromTemplate(templateRef, 0, 0);
                r = p->vf6();
            }
        }
    } else {
        CCCreature* c = new CCCreature(-1, 0, 1);
        if (c) {
            {
                std::wstring name(templateRef->ToCString());
                SpellRimSlots::WaitForTemplateRim(&name);
            }
            ok = c->LoadTemplateAndFinish(templateRef, 0, 0);
            r = c->vf6();
        }
    }
    if (r && ok) {
        r->UpdateAILevel();
        float y=position->y, x=position->x;
        float z=GroundHeight(position,0,0);
        Math::Vector4f v; v.x=x; v.y=y; v.z=z;
        r->SetLocation(this,&v,0);
    } else if (r) {
        delete r;
        r = 0;
    }
    return r;
}

// Candidate for 0x009A8030 FUN_009A8030. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "GASObjectInterface.h"  // verified class header (tools/adopt.py)
namespace GMemory {
    void* __stdcall Alloc(unsigned int size);
}

struct Input {
    char pad0[0x78];
    int unk78;
};

struct RefVTable {
    void (__thiscall *addRef)(void*);
    void (__fastcall *release)(void*, int);
};

template<class T>
class GRefCountBase {
public:
    virtual ~GRefCountBase() throw();
    int unk4;
    RefVTable* unk8;
    int unkC;
};

class GASObject : public GRefCountBase<GASObject>, public GASObjectInterface {
public:
    virtual void vf3(); virtual void vf4(); virtual void vf5(); virtual void vf6();
    virtual void vf7(); virtual void vf8(); virtual void vf9(); virtual void vf10();
    virtual void vf11(); virtual void vf12();
    virtual bool vf13(GASEnvironment*, char*, GASValue*);
    virtual void vf15();
    int pad2[6];
};

class GASRectangleObject : public GASObject {
public:
    inline void* operator new(unsigned int size) throw() {
        void* p = GMemory::Alloc(size);
        if (p) {
            ((int*)p)[1] = 0x56471e89;
            ((int*)p)[2] = 0x9fe1234a;
        }
        return p;
    }
    GASRectangleObject(Input* input) throw();
    void FUN_009A6040(void* a, void* b) throw();
};

struct Value {
    unsigned char type;
    unsigned char p1, p2, p3;
    int unk4;
    int unk8;
    int unkC;
    void FUN_00983360() throw();
    void FUN_00983480(const Value* src) throw();
};

struct GASValueEx : GASValue {
    void FUN_00984200(GASRectangleObject* obj);
};

struct State {
    int unk0;
    GASValueEx* unk4;
    GASObjectInterface* unk8;
    int unkC;
    int unk10;
    int unk14;
    Input* unk18;
    int unk1C;
    Value* FUN_00983430(unsigned int offset) throw();
};

// FUNCTION: 0x009A8030
void FUN_009A8030(State* p) {
    GASRectangleObject* rect;
    if (!p->unk8 || ((int (__thiscall *)(GASObjectInterface*))(*(void***)p->unk8)[2])(p->unk8) != 0x11 || ((bool (__thiscall *)(GASObjectInterface*))(*(void***)p->unk8)[18])(p->unk8)) {
        GASRectangleObject* r = new GASRectangleObject(p->unk18);
        rect = r;
    } else {
        rect = static_cast<GASRectangleObject*>(p->unk8);
        if (rect) {
            rect->GRefCountBase<GASObject>::unk8->addRef(rect);
        }
    }
    p->unk4->FUN_00984200(rect);
    if (p->unk1C > 0) {
        Value vals[4];
        vals[0].type = 0;
        vals[1].type = 0;
        vals[2].type = 0;
        vals[3].type = 0;
        vals[0].FUN_00983480(p->FUN_00983430(0));
        if (p->unk1C > 1) {
            vals[1].FUN_00983480(p->FUN_00983430(1));
            if (p->unk1C > 2) {
                vals[2].FUN_00983480(p->FUN_00983430(2));
                if (p->unk1C > 3) {
                    vals[3].FUN_00983480(p->FUN_00983430(3));
                }
            }
        }
        rect->FUN_009A6040(&p->unk18->unk78, vals);
        int i = 3;
        Value* it = &vals[4];
        do {
            --it;
            if (it->type >= 5) {
                it->FUN_00983360();
            }
            --i;
        } while (i >= 0);
    }
    if (rect) {
        rect->GRefCountBase<GASObject>::unk8->release(rect, 0);
    }
}

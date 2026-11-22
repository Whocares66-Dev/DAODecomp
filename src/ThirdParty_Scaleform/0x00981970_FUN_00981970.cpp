#include "GASObjectInterface.h"  // verified class header (tools/adopt.py)
template<class T> class GRefCountBase { public: virtual ~GRefCountBase() throw(); int pad[3]; };

class GASObject : public GRefCountBase<GASObject>, public GASObjectInterface { public: char pad18[0x18]; virtual void vf3(); virtual void vf4(); virtual void vf5(); virtual void vf6(); virtual void vf7(); virtual void vf8(); virtual void vf9(); virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual bool vf13(GASEnvironment*, char*, GASValue*); virtual void vf15(); GASObject(int); ~GASObject() throw(); };
class GASFunctionObject : public GASObject { public: GASFunctionObject(int); virtual ~GASFunctionObject() throw(); };
struct RefObj { int pad[3]; volatile int refs; void FUN_009802B0() throw(); };
struct FUN_0097B320_t { int refs; void ReleasePair() throw(); };
struct RefThing { int* FUN_00419080() throw(); };
struct Ops { void (__fastcall *addRef)(void*) throw(); };
struct Node { int pad[2]; Ops* ops; };
struct NodePtr { Node* p; NodePtr(Node* n) { if(n) n->ops->addRef(n); p=n; } };
struct ElemArray { void* data; int size; int capacity; ElemArray(const ElemArray& x) : data(0), size(0), capacity(0) { Assign(x); } void Assign(const ElemArray&) throw(); };
struct Context { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual RefThing* v16() throw(); FUN_0097B320_t* FUN_0097DC20() throw(); };
struct Holder { char pad[0x10]; RefObj* obj; };
struct Environment { char pad[0x74]; Context* context; Holder* holder; };
namespace GMemory { void __stdcall Free(void*) throw(); }
class GASAsFunctionObject : public GASFunctionObject {
public:
 int* unk30; RefThing* unk34; FUN_0097B320_t* unk38; NodePtr unk3C; ElemArray unk40; int unk4C, unk50, unk54, unk58, unk5C, unk60; RefObj* unk64; short unk68; char unk6A, unk6B;
 GASAsFunctionObject(Environment*, Node*, int, int, const ElemArray&, int) throw();
 virtual ~GASAsFunctionObject() throw();
};
// Initializes the function object and captures its execution context.
// FUNCTION: 0x00981970
GASAsFunctionObject::GASAsFunctionObject(Environment* env, Node* node, int a, int b, const ElemArray& arr, int kind) throw() : GASFunctionObject(0), unk30(0), unk34(0), unk38(0), unk3C(node), unk40(arr) {



 unk4C=a; unk50=b;
 RefObj* p=env->holder->obj; ++p->refs;
 unk54=0; unk58=0; unk5C=0; unk60=0; unk64=p; ++p->refs; if(--p->refs==0) p->FUN_009802B0();
 unk68=0; unk6A=(char)kind; unk6B=0;
 if(kind!=3) {
 Context* ctx=env->context; FUN_0097B320_t* q=ctx->FUN_0097DC20(); if(q) ++q->refs;
 FUN_0097B320_t* old=unk38; if(old && --old->refs<=0) { old->ReleasePair(); GMemory::Free(old); } unk38=q;
 unk34=ctx->v16();
 if(unk34) { int* r=unk34->FUN_00419080(); int* old=unk30; if(old && --*old==0) GMemory::Free(old); unk30=r; }
 else { int* old=unk30; if(old && --*old==0) GMemory::Free(old); unk30=0; }
 }
}






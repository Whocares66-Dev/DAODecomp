// Preserve the separate cleanup boundaries present in the original.
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
#include "../../scratch/0x009AD560/GASObjectInterface.ext.h"
#include "GRefCountBaseImpl.h"
class GASStyleSheetProto { public: static void setStyle(void*); };
class FUN_00982E20 { public: bool Check(int); };
class FUN_00982E40 { public: void Run(const char*, int, int); };
extern const char DAT_00B50920[];
struct RefObj { char* data; int pad[2]; int refs; int pad10; unsigned length; void FUN_009802B0(); };
class GASObject;
class Value { public: unsigned char type; int data[3]; int* FUN_00983980(int*, GASEnvironment*, int) const; GASObject* FUN_00983120(GASEnvironment*); };
class State { public: Value* FUN_00983430(unsigned); };
class GASObject : public GRefCountBaseImpl, public GASObjectInterface {};
class GASStyleSheetObject : public GASObject {};
struct Args { int pad; Value* result; GASObjectInterface* object; int padC[3]; GASEnvironment* env; int count; };
struct Owner { void FUN_009ABE90(int, const char*, unsigned); char FUN_009AC050(int, int); };
struct RefPtr { int* p; void Release(); void FUN_0090F450(int); void FUN_0090F610(const char*, int); };
int** __fastcall FUN_0090F280(int**);
class CSSStringBuilder : public GASObjectInterface::MemberVisitor { public:
 GASEnvironment* env; RefPtr* str;
 virtual ~CSSStringBuilder() throw() {}
 virtual void FUN_009AD3E0(void*, GASValue*, int);
};
// FUNCTION: 0x009AD560
void GASStyleSheetProto::setStyle(void* self) {
 Args* a = (Args*)self;
 if (!((FUN_00982E20*)self)->Check(0x1f)) { ((FUN_00982E40*)self)->Run(DAT_00B50920,0,0); return; }
 GASObjectInterface* b=a->object;
 GASStyleSheetObject* d;
 struct { RefPtr text; RefObj* str; int visitorStorage[3]; } local;
 if (!b) return;
 d=static_cast<GASStyleSheetObject*>(b);
 if (!d || a->count < 1) goto done;
 if (a->count < 2 || ((State*)self)->FUN_00983430(1)->type == 1) goto removeStyle;
 {
   ((State*)self)->FUN_00983430(0)->FUN_00983980((int*)&local.str,a->env,-1);
   GASObject* obj=((State*)self)->FUN_00983430(1)->FUN_00983120(a->env);
   if (obj) {
    RefPtr& text=local.text;
    FUN_0090F280(&text.p);
    text.FUN_0090F610(local.str->data,-1);
    text.FUN_0090F450('{');

    CSSStringBuilder& visitor=*new(local.visitorStorage) CSSStringBuilder;
    GASEnvironment* env=a->env; visitor.env=env;
    visitor.str=&text;
    GASObjectInterface* iface=static_cast<GASObjectInterface*>(obj);
    iface->vf10((GASStringContext*)((char*)env+0x78), &visitor, 0);
    text.FUN_0090F450('}');
    ((Owner*)((char*)d+0x30))->FUN_009AC050((int)(text.p+3),*text.p&0x7fffffff);
    visitor.CSSStringBuilder::~CSSStringBuilder();
    text.Release();
    RefObj* objstr=local.str; objstr->refs--; int* refs=&objstr->refs; if (*refs==0) { objstr->FUN_009802B0(); _ReadWriteBarrier(); }
    goto done;
   }
   RefObj* objstr=local.str; objstr->refs--; int* refs=&objstr->refs; if (*refs==0) { objstr->FUN_009802B0(); _ReadWriteBarrier(); }
 }
done:
 _ReadWriteBarrier();
 return;
removeStyle:
 {
   ((State*)self)->FUN_00983430(0)->FUN_00983980((int*)&local.str,a->env,-1);
   if (local.str->length>0) { if (*local.str->data=='.') ((Owner*)((char*)d+0x30))->FUN_009ABE90(1,local.str->data,-1); else ((Owner*)((char*)d+0x30))->FUN_009ABE90(0,local.str->data,-1); }
   RefObj* objstr=local.str; objstr->refs--; int* refs=&objstr->refs; if (*refs==0) objstr->FUN_009802B0();
 }
}

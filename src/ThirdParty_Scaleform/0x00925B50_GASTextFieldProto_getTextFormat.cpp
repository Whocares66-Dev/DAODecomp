#include "GASObjectInterface.h"
#include "GRefCountBaseImpl.h"
namespace GMemory { void* __stdcall Alloc(unsigned) throw(); }
struct Object; struct TypeObject; struct TypeVtable { void* unk0; void* unk4; int (__thiscall *getType)(TypeObject*); }; struct TypeObject { TypeVtable* vtable; };
struct GASValueEx : GASValue { double FUN_00983A20(GASEnvironment*); void FUN_00984200(Object*) throw(); };
struct Args { int unk0; GASValueEx* result; GASObjectInterface* object; int unkC[3]; GASEnvironment* env; int count; GASValueEx* FUN_00983430(unsigned); };
struct GFxTextFormat { int unk0[11]; GFxTextFormat() throw(); ~GFxTextFormat() throw(); };
struct GFxTextParagraphFormat : GRefCountBaseImpl {
 int unk10[7];
 GFxTextParagraphFormat() throw();
 GFxTextParagraphFormat(GASEnvironment*) throw();
 GFxTextParagraphFormat(GFxTextFormat*, GFxTextParagraphFormat*, unsigned, unsigned) throw();
 void FUN_009A0320() throw();
 virtual ~GFxTextParagraphFormat() throw() { FUN_009A0320(); }
 void FUN_009A2710(void*, GFxTextFormat*) throw();
 void FUN_009A1CB0(void*, GFxTextParagraphFormat*) throw();
};
struct TextData { int unk0[4]; GFxTextParagraphFormat* unk10; };
struct TextField { int unk0[0x9c/4]; TextData* text; };
struct RefOps { void* unk0; void (__fastcall *release)(void*,int) throw(); };
class GASTextFieldProto { public: static void getTextFormat(Args*); };
// FUNCTION: 0x00925B50
void GASTextFieldProto::getTextFormat(Args* args) {
 typedef int (GASObjectInterface::*KindMethod)();
 if (args->object && ((TypeObject*)args->object)->vtable->getType((TypeObject*)args->object)==4) {
  TextField* field=args->object ? (TextField*)((char*)args->object-0x6c):0;
  unsigned first=0, last=~0u;
  if(args->count>=1) { double v=args->FUN_00983430(0)->FUN_00983A20(args->env); if(v>=0) first=(unsigned)v; }
  if(args->count>=2) { double v=args->FUN_00983430(1)->FUN_00983A20(args->env); if(v>=0) last=(unsigned)v; }
  if(first<=last) {
   int fmtStorage[11], paraStorage[11]; GFxTextFormat& fmt=*(GFxTextFormat*)fmtStorage; GFxTextParagraphFormat& para=*(GFxTextParagraphFormat*)paraStorage; fmt.GFxTextFormat::GFxTextFormat(); para.GFxTextParagraphFormat::GFxTextParagraphFormat();
   field->text->unk10->GFxTextParagraphFormat::GFxTextParagraphFormat(&fmt,&para,first,last);
   GFxTextParagraphFormat* p=(GFxTextParagraphFormat*)GMemory::Alloc(0x88);
   if(p) { ((unsigned*)p)[1]=0x56471e89; ((unsigned*)p)[2]=0x9fe1234a; p=new(p) GFxTextParagraphFormat(args->env); } else p=0;
   p->FUN_009A2710((char*)args->env+0x78,&fmt); p->FUN_009A1CB0((char*)args->env+0x78,&para);
   args->result->FUN_00984200((Object*)p); if(p) ((RefOps*)((unsigned*)p)[2])->release(p,0);
   para.GFxTextParagraphFormat::~GFxTextParagraphFormat(); fmt.~GFxTextFormat();
  } else { GASValueEx* result=args->result; result->FUN_00983360(); result->type=0; }
 } else { GASValueEx* result=args->result; result->FUN_00983360(); result->type=0; }
}





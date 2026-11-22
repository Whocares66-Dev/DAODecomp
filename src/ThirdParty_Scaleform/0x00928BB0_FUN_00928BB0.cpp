#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
#include <stddef.h>
namespace GMemory { void __stdcall Free(void*); }
namespace GUTF8Util { int __stdcall GetLength(const char*,int); void __stdcall DecodeString(unsigned short*,const char*,int); }
struct StackBuf { unsigned short* ptr; unsigned capacity; unsigned short buf[512]; };
struct WideBuf { unsigned short* data; unsigned length; unsigned short* inlineBuf; unsigned capacity; bool Resize(unsigned); void Clear(); void Trim(); };
struct GArrayData { void* data; unsigned size, capacity; void FUN_00925160(unsigned); };
struct ScaleformUnknown { char pad[0x28]; unsigned char flags; int FUN_009884B0(); void FUN_00988540(WideBuf*); };
struct ScaleformObject { char pad[0x64]; union { unsigned char flags; struct { unsigned char selected:1; }; }; unsigned GetDword_0x20(); void FUN_00999880(unsigned,bool); };
struct Object { char pad[0x10]; ScaleformUnknown* text; char pad14[0x108]; ScaleformObject* selection; void FUN_00990D60(const char*,int); void FUN_00990D90(unsigned short*,int); void FUN_00990E60(const char*,int,char,GArrayData*,void*); void FUN_00990ED0(unsigned short*,int,char,GArrayData*,void*); };
struct TextString { char pad[12]; char text[1]; };
struct StringRef { TextString* ptr; void FUN_0090F6E0(const char*); };
struct TextData { char pad[0x30]; };
struct TextDataRef { TextData* ptr; };
__forceinline void* GetStyle(TextDataRef* r) { TextData* p = r ? r->ptr : 0; return p ? (char*)p+0x30 : 0; }
struct Translator; struct ReleaseVtable { void* unused; void (__fastcall *release)(Translator*, int); };
struct Translator { int unk4; ReleaseVtable* release; virtual void v0(); virtual unsigned flags(); virtual bool translate(WideBuf*,const unsigned short*); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); };
struct TranslationState { virtual void v0(); virtual void v1(); virtual void v2(); virtual Translator* get(int); };
struct Movie { char pad[0x10]; TranslationState state; void FUN_00927440(); };
struct GFxEditTextCharacter { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual Movie* movie(); char pad[0x98]; Object* obj; char padA0[0x24]; union { unsigned short flags; struct { unsigned short bit0:3, disabled:1, html:1, rest:11; }; }; char padC6[2]; StringRef str; TextDataRef* data; void FUN_009267E0(); void FUN_00923710(GArrayData*); void FUN_009287F0(); void FUN_00928BB0(const char*,bool); };
void __fastcall FUN_009267E0(GFxEditTextCharacter*,void*) throw();
extern unsigned short DAT_00ADEF14;
// Updates text, optionally translating and parsing markup.
// FUNCTION: 0x00928BB0
void GFxEditTextCharacter::FUN_00928BB0(const char* text, bool markup) {
 if (data && data->ptr) markup=true;
 str.FUN_0090F6E0(text);
 if (markup) flags |= 0x1000; else flags &= ~0x1000;
 const char* utf8 = str.ptr->text;
 bool changed=false;
 if ((unsigned char)disabled == 0) {
  TranslationState* state=&movie()->state; Translator* tr=state->get(3);
  if (tr) {
   StackBuf a, b; a.ptr=a.buf; a.capacity=512; b.ptr=b.buf; b.capacity=512;
   WideBuf out={a.ptr,0,a.ptr,a.capacity}, in={b.ptr,0,b.ptr,b.capacity};
   bool ok;
   if (markup && !(tr->flags() & 1)) {
    FUN_009267E0();
    obj->FUN_00990E60(utf8,-1,html,0,GetStyle(data));
    WideBuf tmp={0,0,0,0};
    obj->text->FUN_00988540(&tmp);
    if ((unsigned char)(tr->flags() >> 2) & 1) tmp.Trim();
    ok=tr->translate(&out,tmp.data ? tmp.data : &DAT_00ADEF14);
    tmp.Clear();
   } else {
    in.Resize(GUTF8Util::GetLength(utf8,-1)+1);
    GUTF8Util::DecodeString(in.data,utf8,-1);
    ok=tr->translate(&out,in.data ? in.data : &DAT_00ADEF14);
   }
   if (ok) {
    if ((unsigned char)(tr->flags() >> 1) & 1) {
     FUN_009267E0();
     GArrayData arr={0,0,0};
     void* style=GetStyle(data);
     obj->FUN_00990ED0(out.data ? out.data : &DAT_00ADEF14,-1,html,&arr,style);
     if (arr.size > 0) FUN_00923710(&arr);
     arr.FUN_00925160(0); if (arr.data) GMemory::Free(arr.data);
    } else obj->FUN_00990D90(out.data ? out.data : &DAT_00ADEF14,-1);
    changed=true;
   }
   in.Clear(); out.Clear(); tr->release->release(tr,0);
   if (ok) goto done;
  }
 }
 if (markup) {
  FUN_009267E0();
  GArrayData arr={0,0,0};
  obj->FUN_00990E60(utf8,-1,html,&arr,GetStyle(data));
  if (arr.size > 0) FUN_00923710(&arr);
  arr.FUN_00925160(0); if (arr.data) GMemory::Free(arr.data);
 } else obj->FUN_00990D60(utf8,-1);
 done:
 Object* current=obj;
 if (current->selection) { unsigned char f = current->selection->flags & 1; _ReadWriteBarrier(); if (f) goto afterSelection;
  unsigned n=current->text->FUN_009884B0();
  ScaleformObject* selection=obj->selection;
  if (selection->GetDword_0x20()>n) obj->selection->FUN_00999880(n,false);
 }
 afterSelection:
 if (data && data->ptr && (obj->text->flags & 1)) FUN_009287F0();
 if (changed) ((Movie*)this)->FUN_00927440();
 flags |= 0x2000;
}



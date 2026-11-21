#include <string.h>
struct __single_inheritance FUN_0043E110_Class;
typedef void (FUN_0043E110_Class::*Method)(int,int);
void FUN_00437B40();
struct MethodBinding { FUN_0043E110_Class* object; Method method; __forceinline MethodBinding(FUN_0043E110_Class* target, Method member) { method=member; object=target; } };
struct Callback { void (*fn)(); struct { FUN_0043E110_Class* object; unsigned words[4]; } storage; __forceinline Callback(FUN_0043E110_Class* target, Method method) : fn(FUN_00437B40) { MethodBinding binding(target,method); memset(storage.words,0,sizeof(storage.words)); memcpy(&storage,&binding,sizeof(binding)); } };
struct FUN_00420FF0 { bool Add(int, Callback, unsigned); };
struct FUN_00438420_Class { char pad[0x33d4]; FUN_00420FF0 callbacks; void FUN_00438420(int, FUN_0043E110_Class*, Method, unsigned); void FUN_00438470(int, FUN_0043E110_Class*, Method, int, int); };
struct FeslFields { int data[16]; void* FUN_00424460(unsigned char*,int); void FUN_004244C0(); };
struct FeslInterface { virtual FUN_00438420_Class* vf0(); virtual void vf4(); virtual void vf8(); virtual void vfC(); virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1c(); virtual void vf20(); virtual void vf24(); virtual void vf28(FeslFields*, void*, void*, int, int); };
struct Container { char pad[0x40]; char* begin; char* end; void* FUN_00437BF0(int); };
struct FeslLookup { virtual void vf0(); virtual void vf4(); virtual void vf8(); virtual void vfC(); virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1c(); virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2c(); virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3c(); virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4c(); virtual void vf50(); virtual void vf54(); virtual void vf58(); virtual void vf5c(); virtual void vf60(); virtual void vf64(); virtual int vf68(); Container* FUN_00439C00(const char*); int FUN_00437650(int); };
struct FeslManager { virtual void vf0(); virtual void vf4(); virtual void vf8(); virtual void vfC(); virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1c(); virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2c(); virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual FeslLookup* vf3c(); virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4c(); virtual void vf50(); virtual void vf54(); virtual void vf58(); virtual void vf5c(); virtual FeslInterface* vf60(); };
extern FeslManager* DAT_00C1D9E4;
int __fastcall FUN_00437650(FeslLookup*, void*, int);
void __fastcall FUN_00438470(FUN_00438420_Class*, void*, int, FUN_0043E110_Class*, Method, int, int);
struct FUN_0043E110_Class { virtual void vf0(); virtual void vf4(); virtual void vf8(); virtual int vfC(); char key[0x64]; int unk68[4]; int unk78; void FUN_0043E500(int,int); void FUN_0043F720(); };
// Advances to the next entry and schedules its completion callback.
// FUNCTION: 0x0043F720
void FUN_0043E110_Class::FUN_0043F720() {
 unk78 = vfC();
 FeslLookup* first = DAT_00C1D9E4->vf3c();
 Container* c = first->FUN_00439C00(key);
 if (c) {
  if (unk78 >= (c->end-c->begin)/0x88-1) {
   FUN_00438420_Class* p = DAT_00C1D9E4->vf60()->vf0();
   FeslLookup* l = DAT_00C1D9E4->vf3c();
   p->FUN_00438420(l->FUN_00437650(-0x2c8), this, &FUN_0043E110_Class::FUN_0043E500, 0);
   return;
  }
  char* entry = (char*)c->FUN_00437BF0(unk78+1);
  if (entry) {
   FeslFields fields; int buffer[64];
   fields.FUN_00424460((unsigned char*)buffer,256);
   void* value = entry+0x3c;
   FeslInterface* iface;
   FeslLookup* lookup = DAT_00C1D9E4->vf3c();
   iface = DAT_00C1D9E4->vf60();
   typedef void (__thiscall *Submit)(FeslInterface*, FeslFields*, void*, void*, int, int);
   Submit* submit = (Submit*)*(void**)iface + 10;
   (*submit)(iface,&fields,unk68,&value,1,lookup->vf68());
   DAT_00C1D9E4->vf60()->vf0()->FUN_00438470((int)&fields,this,&FUN_0043E110_Class::FUN_0043E500,0,10000);
   fields.FUN_004244C0();
   return;
  }
 }
 FUN_00438420_Class* p = DAT_00C1D9E4->vf60()->vf0();
 FeslLookup* l = DAT_00C1D9E4->vf3c();
 int status = l->FUN_00437650(-0x2ca);
 Callback cb(this, &FUN_0043E110_Class::FUN_0043E500);
 p->callbacks.Add(status,cb,0);
}





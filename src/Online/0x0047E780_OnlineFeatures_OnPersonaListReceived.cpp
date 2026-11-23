#include <xstring>
// FromLong returns a pool string through the ECX result pointer.
#define AssignInt(a,b) AssignInt(a,b); static ECString __thiscall FromLong(long, const wchar_t*)
#include "ECBase/ECString.h"
#undef AssignInt
// Keep the one-argument VC8 wrapper out of line, as in the executable.
template<> __declspec(noinline) ECBase::PoolString& ECBase::PoolString::append(const ECBase::PoolString&);

int __cdecl rand();
struct FeslBuffer {
 char data[0x3f]; char unk3F; int unk40,unk44; char unk48;
 void* FUN_00432360(const char*,char,int,int);
 void FUN_004323B0();
 __forceinline FeslBuffer(const char* text) { FUN_00432360(text,1,0,0); }
 __forceinline ~FeslBuffer() { FUN_004323B0(); }
};
class OnlineSub {
public:
 virtual void vf00();
 virtual void vf04();
 virtual void vf08();
 virtual void vf0C();
 virtual void vf10();
 virtual void vf14();
 virtual void vf18();
 virtual void vf1C();
 virtual void vf20();
 virtual void vf24();
 virtual void vf28();
 virtual void vf2C();
 virtual void vf30();
 virtual void vf34();
 virtual void vf38();
 virtual void vf3C();
 virtual void vf40();
 virtual void vf44();
 virtual void vf48();
 virtual void vf4C();
 virtual void vf50();
 virtual void vf54(int);
};
class PersonaList {
public: virtual int vf00(); virtual void* vf04(int);
};
class Manager {
public:
 virtual void vf00();
 virtual void vf04();
 virtual void vf08();
 virtual void vf0C();
 virtual void vf10();
 virtual void vf14();
 virtual void vf18();
 virtual void vf1C();
 virtual void vf20();
 virtual void vf24();
 virtual void vf28();
 virtual void vf2C();
 virtual void vf30();
 virtual void vf34();
 virtual void vf38();
 virtual void vf3C();
 virtual void vf40();
 virtual void vf44();
 virtual void vf48();
 virtual void vf4C();
 virtual void vf50();
 virtual void vf54(FeslBuffer*); virtual void vf58(void*);
};
Manager* FUN_0041E260();
class OnlineFeatures {
public:
 char pad0[0x64]; OnlineSub sub64; char pad68[12]; OnlineSub sub74; char pad78[0xDD-0x78]; unsigned char flagDD;
 void OnPersonaListReceived(PersonaList*);
};
#pragma auto_inline(off)
// FUNCTION: 0x0047E780
void OnlineFeatures::OnPersonaListReceived(PersonaList* personaList) {
 flagDD=1;
 sub64.vf54(1);
 sub74.vf54(0);
 if (personaList->vf00() > 0) {
  FUN_0041E260()->vf58(personaList->vf04(0));
 } else {
  ECBase::ECString name(L"DragonAge_");
  name.append(ECBase::ECString::FromLong(rand(),0));
  if (name.size() > 0x3f) name=name.Left(0x3f);
  FeslBuffer buffer(name.ToUtf8().c_str());
  FUN_0041E260()->vf54(&buffer);
 }
}


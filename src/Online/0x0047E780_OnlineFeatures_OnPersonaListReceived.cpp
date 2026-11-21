void __cdecl operator delete(void*) throw();
int __cdecl rand();
namespace std {
class string {
public:
 int pad; union { char buf[16]; char* ptr; } data; unsigned len, cap;
 ~string() { if (cap >= 16) ::operator delete(data.ptr); cap=15; len=0; data.buf[0]=0; }
 const char* c_str() const { return cap >= 16 ? data.ptr : data.buf; }
};
class wstring {
public:
 int pad; union { wchar_t buf[8]; wchar_t* ptr; } data; unsigned len,cap;
 wstring(const wchar_t*);
 wstring() {}
 ~wstring();
 wstring& append(const wstring&);
 wstring& operator=(const wstring&);
 string FUN_004C3AE0();
};
}
namespace ECBase {
class ECString {
public:
 int pad[7];
 __forceinline ECString(int (*get)(), std::wstring*& result) { result=&FromLong(get(),0); }
 __forceinline ~ECString() { ((std::wstring*)this)->~wstring(); }
 std::wstring& FromLong(long,const wchar_t*);
 std::wstring Left(unsigned);
};
}
struct FeslBuffer {
 char data[0x3f]; char unk3F; int unk40,unk44; char unk48;
 void* FUN_00432360(const char*,char,int,int);
 void FUN_004323B0();
 FeslBuffer(const char* text) { FUN_00432360(text,1,0,0); }
 ~FeslBuffer() { FUN_004323B0(); }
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
// FUNCTION: 0x0047E780
void OnlineFeatures::OnPersonaListReceived(PersonaList* personaList) {
 flagDD=1;
 sub64.vf54(1);
 sub74.vf54(0);
 if (personaList->vf00() > 0) {
  FUN_0041E260()->vf58(personaList->vf04(0));
 } else {
  std::wstring name(L"DragonAge_");
  std::wstring* result;
  name.append((ECBase::ECString(rand,result),*result));
  if (name.len > 0x3f) name=((ECBase::ECString*)&name)->Left(0x3f);
  FeslBuffer buffer(name.FUN_004C3AE0().c_str());
  FUN_0041E260()->vf54(&buffer);
 }
}

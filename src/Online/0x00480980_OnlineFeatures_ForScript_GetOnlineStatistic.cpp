#include <string.h>
#pragma pointers_to_members(full_generality, multiple_inheritance)
__forceinline void copyText(char* dst, const char* src) { char c; do { c=*src++; *dst++=c; } while(c); }
class OnlineFeatures;
typedef void (OnlineFeatures::*MemberCallback)(void*, int);
struct FeslFields;
struct FUN_00433700_Class { void FUN_00433700(FeslFields*, OnlineFeatures*, MemberCallback, int, int); };
namespace std {
struct string {
 int pad; union { char* ptr; char buf[16]; } u; unsigned size, res;
 __forceinline ~string() { if (res >= 16) operator delete(u.ptr); }
 const char* c_str() const { return res >= 16 ? u.ptr : u.buf; }
};
struct wstring { int data[7]; ~wstring(); string FUN_004C3AE0(); };
}
struct Blob { unsigned char IsDwordSet_0x20(); unsigned GetDword_0x20(); };
struct VObj {
 virtual FUN_00433700_Class* vf00(); virtual void vf04(); virtual unsigned __int64 vf08(); virtual void vf0c();
 virtual void vf10(Blob*, void*, void*, int, int, int); virtual void vf14(); virtual void vf18(); virtual VObj* vf1c();
 virtual void vf20(); virtual void vf24(); virtual VObj* vf28(); virtual void vf2c(); virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3c(); virtual void vf40(); virtual void vf44(); virtual VObj* vf48();
};
VObj* FUN_0041E250();
class OnlineFeatures {
public:
 char pad0[0xde]; unsigned char unkDE; char pad1[0x6d0c-0xdf]; Blob* p6D0C;
 bool ForScript_GetOnlineStatistic(std::wstring name, int flags);
 std::wstring GetFeslErrorText(int, int, void*);
 void OnStatisticReceived(void*, int);
};
// FUNCTION: 0x00480980
bool OnlineFeatures::ForScript_GetOnlineStatistic(std::wstring name, int flags) {
 if (unkDE) {
  char buf[128]; buf[0] = 0; memset(buf+1,0,127);
  struct { char* p; unsigned lo, hi; int one; int unused; } args; args.p = buf; args.lo = 0; args.hi = 0; args.one = 0;
  *(unsigned __int64*)&args.lo = FUN_0041E250()->vf48()->vf28()->vf08(); args.one = 1;
  copyText(buf, name.FUN_004C3AE0().c_str());
  FUN_0041E250()->vf1c()->vf10(p6D0C, &args.lo, &args.p, 1, flags, 0);
  if (p6D0C->IsDwordSet_0x20() != 1 && p6D0C->GetDword_0x20() == 0) {
   FUN_0041E250()->vf1c()->vf00()->FUN_00433700((FeslFields*)p6D0C, this, &OnlineFeatures::OnStatisticReceived, 0, 10000);
   return true;
  }
  GetFeslErrorText(p6D0C->GetDword_0x20(), 0, 0);
 }
 return false;
}




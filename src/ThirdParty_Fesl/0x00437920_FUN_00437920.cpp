#include <string.h>
namespace Fesl {
class FeslDate {
public:
 virtual void f();
 unsigned char a,b; unsigned short c;
 __forceinline FeslDate(const FeslDate& x):a(x.a),b(x.b),c(x.c) {}
};
class FeslDateTime : public FeslDate {
public:
 unsigned char d,e,f;
 void* FUN_00437920(const void* src);
 __forceinline FeslDateTime(const FeslDateTime& x):FeslDate(x),d(x.d),e(x.e),f(x.f) {}
};
}
// Copies a record containing two dates and two 32-byte fields.
// FUNCTION: 0x00437920
void* Fesl::FeslDateTime::FUN_00437920(const void* src) {
 void* out = this;
 int* a=(int*)out; const int* b=(const int*)src;
 a[0]=b[0]; a[1]=b[1]; a[2]=b[2]; a[3]=b[3];
 ((Fesl::FeslDateTime*)(a+4))->FeslDateTime::FeslDateTime(*(const Fesl::FeslDateTime*)(b+4));
 ((Fesl::FeslDateTime*)(a+7))->FeslDateTime::FeslDateTime(*(const Fesl::FeslDateTime*)(b+7));
 a[10]=b[10];
 memcpy(a+11,b+11,32); memcpy(a+19,b+19,32);
 return out;
}


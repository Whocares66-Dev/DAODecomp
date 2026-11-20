namespace Fesl {
struct Block { int x[8]; };
class FeslDate { public: virtual ~FeslDate(); unsigned char a,b; unsigned short c; FeslDate(const FeslDate& o):a(o.a),b(o.b),c(o.c) {} };
class FeslDateTime : public FeslDate { public: unsigned char d,e,f; int g; Block h,i; __forceinline FeslDateTime(const FeslDateTime& o):FeslDate(o),d(o.d),e(o.e),f(o.f),g(o.g),h(o.h),i(o.i) {} };
}
// Copies a prefix, date and time fields, and two trailing blocks.
// FUNCTION: 0x00437A50
void* __fastcall FUN_00437A50(void* dst, int, const void* src) {
 int* a=(int*)dst; const int* b=(const int*)src;
 a[0]=b[0]; a[1]=b[1]; a[2]=b[2]; a[3]=b[3];
 ((Fesl::FeslDateTime*)(a+4))->FeslDateTime::FeslDateTime(*(const Fesl::FeslDateTime*)(b+4));
 return dst;
}


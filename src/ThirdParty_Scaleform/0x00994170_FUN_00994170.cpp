#include <new>
namespace GMemory { void* __stdcall Alloc(unsigned); }
unsigned* __fastcall FUN_009DC6D0(unsigned*);
class GFxDrawingContext { public: GFxDrawingContext() throw(); char pad[0x90]; };
struct Base { unsigned v[6]; char flag1, flag2; short pad; __forceinline Base() { FUN_009DC6D0(v); } };
struct DrawingData { static void* operator new(unsigned n) throw() { return GMemory::Alloc(n); } Base base; GFxDrawingContext context; float a,b; short c; __forceinline DrawingData() throw() : context() { a = -1.0f; b = -1.0f; c = 0; } };
struct Range { unsigned start, length; };
class Holder { public: char pad[0x1c]; DrawingData* data; char pad20[4]; unsigned a,b; void FUN_00994170(unsigned, unsigned); };
Range* __fastcall FUN_00994110(Holder*);
// Stores the endpoints and updates the normalized range and drawing cache.
// FUNCTION: 0x00994170
void Holder::FUN_00994170(unsigned a, unsigned b) {
 this->a = a; this->b = b;
 if (!data) { data = new DrawingData; }
 if (b < a) { unsigned t = b; b = a; a = t; }
 Range* r = FUN_00994110(this);
 unsigned length = b - a;
 if (r->start != a || r->length != length) { r->start = a; r->length = length; DrawingData* d = data; d->base.flag1 = 0; d->base.flag2 = 0; }
}






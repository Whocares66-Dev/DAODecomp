struct StringView { unsigned length; const unsigned char* text; };
__forceinline StringView View(const unsigned* p) { StringView v; v.length = *p & 0x7fffffff; v.text = (const unsigned char*)(p+3); return v; }
__forceinline unsigned Hash(const unsigned char* data, unsigned i) { unsigned hash = 0x1505; do { --i; hash = hash * 0x1003f + data[i]; } while (i > 0); return hash; }
struct StringRef { unsigned* p; int FUN_0090EEA0(); };
struct Value { char pad[16]; unsigned* p10; StringRef p14; unsigned char* p18; void* p1c; unsigned p20; short p24; unsigned short p26; unsigned char p28; char pad29; union { unsigned short flags; struct { unsigned short f0:1, f1:1, f2:1, f3:1, f4:4, f8:1, f9:1, f10:1, rest:5; }; }; };
unsigned __stdcall FUN_0090F100(const unsigned char*, unsigned, unsigned);
unsigned __fastcall FUN_009A0420(unsigned char*);
// Hashes the value's packed fields and optional strings.
// FUNCTION: 0x009A0530
unsigned __stdcall FUN_009A0530(Value* v) {
 unsigned data[4]; data[1]=0; data[0]=0;
 data[2]=0; data[3]=0;
 if ((*(unsigned char*)&v->flags & 1) || ((unsigned char)(unsigned short)(v->flags >> 10) & 1)) data[0]=v->p20;
 if (((unsigned char)(v->flags >> 1)) & 1) data[1]=v->p24;
 if (((unsigned char)(v->flags >> 3)) & 1) data[1] |= (unsigned)v->p26 << 16;
 data[0] |= (unsigned)v->p28 << 24;
 data[1] |= (unsigned)v->flags << 24;
 
 if (v->p1c) data[2]=1;
 if (((unsigned char)(v->flags >> 9) & 1) && v->p18) data[3]=FUN_009A0420(v->p18);
 unsigned hash=Hash((unsigned char*)data,16);
 if (((unsigned char)(v->flags >> 2)) & 1) { StringView view=View(v->p10); hash ^= FUN_0090F100(view.text,view.length,0x1505); }
 if ((v->flags & 0x100) && v->p14.FUN_0090EEA0()) { StringView view=View(v->p14.p); hash ^= FUN_0090F100(view.text,view.length,0x1505); }
 return hash;
}



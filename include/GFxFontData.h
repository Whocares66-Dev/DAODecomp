#pragma once
#include <windows.h>
#include <string.h>
#include <GRefCountBaseImpl.h>
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct Rect { float x1,y1,x2,y2; };
struct Glyph { float width; short x,y; unsigned short w,h; };
struct Shape { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void GetBounds(Rect*); };
class GRefCountedObject { public: void AddRef(); };
class GMemory { public: static void* __stdcall Alloc(unsigned); static void __stdcall Free(void*); };
struct Node;
struct NodeOps { void* f0; void (__fastcall *release)(Node*, int); };
struct Node { int a,b; NodeOps* ops; };
struct Table;
void __fastcall FUN_0090B3D0(Table**);
struct Buf28 { void* data; unsigned count,capacity; __forceinline Buf28() : data(0),count(0),capacity(0) {} __forceinline Buf28(int) {} void Reset(int); };
template<class T> struct GArrayDataBase { T* data; unsigned count,capacity; __forceinline GArrayDataBase() : data(0),count(0),capacity(0) {} __forceinline GArrayDataBase(int) {} void Clear(); };
struct HEntry { int next; unsigned short key,value; };
struct HTable { int unk0; unsigned mask; HEntry entries[1]; };
struct HashIndex { HTable* table; unsigned FUN_00960E10(const unsigned short*,unsigned); };
struct DAOHashTable { int unk0; unsigned mask; };
class DAOHashOwner { public: DAOHashTable* table; int Lookup(const unsigned char*); void Destroy(); };
extern float DAT_00B4CC88;
template<class T> class GRefCountBase : public GRefCountBaseImpl { public: __forceinline GRefCountBase() {} };
class GFxFont : public GRefCountBase<GFxFont> {
public:
 __forceinline GFxFont(unsigned flags=0) : unk10(0),unk14(0),unk18(0),unk1C(flags) { SetRefCountMode(1); }
 virtual ~GFxFont() throw() {}
 virtual int GetTechnique() = 0;
 virtual void vf08(void*) {}
 virtual int FUN_00962840(unsigned short) = 0;
 virtual void vf10() = 0; virtual void vf14() = 0;
 virtual GRefCountedObject* Get(unsigned,unsigned) = 0;
 virtual void vf1C() = 0;
 virtual float v8(unsigned) = 0;
 virtual float vfunction10(unsigned short,unsigned short) = 0;
 virtual float FUN_0095E410(unsigned) = 0;
 virtual float vfunction12(unsigned) = 0;
 virtual Rect* FUN_0095E4C0(unsigned,Rect*) = 0;
 virtual int GetColumnCount(); virtual void vf38() = 0;
 virtual bool vf3C() { return true; } virtual void vf40();
 float unk10,unk14,unk18; unsigned unk1C;
};
class GFxFontData : public GFxFont {
public:
 GFxFontData() throw(); GFxFontData(const char*,unsigned) throw();
 virtual ~GFxFontData() throw();
 virtual int GetTechnique();
 virtual void vf08(void*);
 virtual int FUN_00962840(unsigned short);
 virtual void vf10(); virtual void vf14();
 virtual GRefCountedObject* Get(unsigned,unsigned);
 virtual void vf1C();
 virtual float v8(unsigned);
 virtual float vfunction10(unsigned short,unsigned short);
 virtual float FUN_0095E410(unsigned);
 virtual float vfunction12(unsigned);
 virtual Rect* FUN_0095E4C0(unsigned,Rect*);
 virtual int GetColumnCount(); virtual void vf38();
 virtual bool vf3C(); virtual void vf40();
 char* unk20; Node* unk24;
 Buf28 unk28;
 union { Table* table; HashIndex data; };
 GArrayDataBase<Glyph> glyphArray;
 DAOHashOwner fontData;
};

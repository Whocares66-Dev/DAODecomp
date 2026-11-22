#pragma once
#include <intrin.h>
#include <new>
#include <wchar.h>
#pragma intrinsic(_ReadWriteBarrier)
void __cdecl _invalid_parameter_noinfo();
void __cdecl operator delete(void*);
class CEzLcd;
class CLCDBase { public: virtual ~CLCDBase(); virtual long Initialize(); virtual void Shutdown(); };
class CLCDCollection : public CLCDBase { public: virtual ~CLCDCollection(); };
class CLCDManager : public CLCDCollection { public: virtual ~CLCDManager(); virtual long Initialize(); virtual void Shutdown(); void SetExpiration(int); int FUN_00898C40(const int*, int); int FUN_00898D50(const struct Settings*, int); void Reset(); };
class CEzLcdPage : public CLCDManager { public:
 char pad[0x98]; CEzLcdPage(CEzLcd*, int, int); ~CEzLcdPage();
 int SetText(int,int); int SetBitmap(int,int); int SetOrigin(int,int,int); int SetVisible(int,int); int FUN_00897E10(int,int,int,int,int); int FUN_008980A0(int,int);
};
class CLCDOutput : public CLCDManager { public:
 CLCDOutput(); virtual ~CLCDOutput(); virtual long Initialize(); virtual void Shutdown();
 virtual void vf0c(); virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1c(); virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2c(); virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3c(); virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4c(); virtual void vf50(); virtual void vf54(); virtual void vf58(); virtual void vf5c(); virtual void vf60(); virtual void vf64(); virtual void vf68(); virtual void vf6c(); virtual void vf70(unsigned);
 char pad[0xcc]; void SetAsForeground(int); void AddScreen(CEzLcdPage*); void LockScreen(CEzLcdPage*);
};
class LogitechLCDState { public: void Reset(); };
struct Pair { int a,b; };
struct Settings { const wchar_t* name; int a,b,c,d,e,f,g,h,i; };
namespace std {
template<class T> class vector { public:
 int unk0; T *first,*last,*endstorage;
 vector() : first(0), last(0), endstorage(0) {}
 class iterator { public: vector* owner; T* ptr;
 __forceinline iterator(vector* v,T* p) { if (!(v != 0 && v->first <= p && p <= v->last)) _invalid_parameter_noinfo(); owner=v; ptr=p; }
 __forceinline iterator(vector* v,T* p,int):owner(v),ptr(p) {}
 __forceinline bool operator!=(const iterator& r) const { if(owner!=r.owner) _invalid_parameter_noinfo(); return ptr!=r.ptr; }
 __forceinline T& operator*() const { if(ptr>=owner->last) _invalid_parameter_noinfo(); return *ptr; }
 __forceinline iterator& operator++() { if(ptr>=owner->last) _invalid_parameter_noinfo(); ++ptr; return *this; }
 __forceinline iterator& operator+=(int n) { if(!owner) _invalid_parameter_noinfo(); if(ptr+n>owner->last || ptr+n<owner->first) _invalid_parameter_noinfo(); ptr+=n; return *this; }
 __forceinline iterator operator+(int n) const { iterator tmp=*this; return tmp+=n; }
 };
 __forceinline iterator begin() { return iterator(this,first); }
 __forceinline iterator end() { T* limit=last; if(first>limit) _invalid_parameter_noinfo(); return iterator(this,limit,0); }
 void push_back(const T&);
 int size() const { if(first==0) return 0; return last-first; }
 __forceinline void _Tidy() { _ReadWriteBarrier(); if(first) operator delete(first); first=0; last=0; endstorage=0; }
 ~vector() { _Tidy(); _ReadWriteBarrier(); }
}; }
class CEzLcd { public:
 virtual void vfunction1(unsigned); virtual void vfunction2(unsigned);
 int unk4,unk8; wchar_t name[260]; CLCDOutput lcdOutput; CEzLcdPage* page; std::vector<CEzLcdPage*> pages;
 union { int unk2F8; int pageCount; }; int unk2FC,unk300,unk304;
 union { struct { int unk308,unk30C,unk310,unk314; }; int buttonState[4]; };
 int unk318,unk31C,unk320,unk324; Pair* unk328; int unk32C,unk330,unk334,unk338;
 CEzLcd(); ~CEzLcd(); int SetText(int,int); int SetBitmap(int,int); int SetOrigin(int,int,int); int SetVisible(int,int); int ButtonIsPressed(int); int SetAsLCDForegroundApp(int); int AddText(int,int,int,int); int AddBitmap(); int ModifyControlsOnPage(int); int FUN_00897530(int); void Update();
 __forceinline void AddPage(CLCDManager* const& entry, CEzLcdPage* p) { p->Initialize(); p->SetExpiration(-1); ((std::vector<CLCDManager*>&)pages).push_back(entry); }
 int AddNewPage(); int Initialize(const wchar_t*,int,int,Pair*,int,int);
};




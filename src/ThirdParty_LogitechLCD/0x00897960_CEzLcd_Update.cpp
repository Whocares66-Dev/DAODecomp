extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
typedef unsigned long DWORD;
__declspec(dllimport) DWORD __stdcall GetTickCount();
void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> class vector {
public:
    int unk0;
    T *first, *last, *limit;
    class iterator {
    public:
        vector *owner;
        T *ptr;
        iterator(T *p, vector *v) {
            if (!(v != 0 && v->first <= p && p <= v->last)) _invalid_parameter_noinfo();
            owner = v; ptr = p;
        }
        bool operator==(const iterator &r) const {
            if (!(owner != 0 && owner == r.owner)) _invalid_parameter_noinfo();
            return ptr == r.ptr;
        }
        bool operator!=(const iterator &r) const { return !(*this == r); }
        T &operator*() const {
            if (!owner) _invalid_parameter_noinfo();
            if (!(ptr < owner->last)) _invalid_parameter_noinfo();
            return *ptr;
        }
        iterator &operator++() {
            if (!owner) _invalid_parameter_noinfo();
            if (!(ptr < owner->last)) _invalid_parameter_noinfo();
            ++ptr; return *this;
        }
    };
    iterator begin() { return iterator(first, this); }
    iterator end() { return iterator(last, this); }
};
}
class CEzLcdPage {};
struct Pair { int a,b; };
class LogitechLCDState { public: virtual void vf00(); void Reset(); };
class CLCDManager : public LogitechLCDState { public: int FUN_00898C40(const int*, int); };
class CLCDOutput : public CLCDManager {
public:
 virtual void vf04(); virtual void vf08(); virtual void vf0c();
 virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1c();
 virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2c();
 virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3c();
 virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4c();
 virtual void vf50(); virtual void vf54(); virtual void vf58(); virtual void vf5c();
 virtual void vf60(); virtual void vf64(); virtual void vf68(); virtual void vf6c(); virtual void vf70(unsigned);
 char pad[0xcc];
 void AddScreen(CEzLcdPage*); void LockScreen(CEzLcdPage*);
};
class CEzLcd {
public:
 char pad0[12]; wchar_t name[260]; CLCDOutput lcdOutput; CEzLcdPage* page;
 std::vector<CEzLcdPage*> pages;
 int unk2F8,unk2FC,unk300,unk304,unk308,unk30C,unk310,unk314,unk318,unk31C,unk320,unk324;
 Pair* unk328; int unk32C,unk330,unk334,unk338;
 int FUN_00897530(int); void Update();
};
struct TimerInit { ~TimerInit() {} operator DWORD() { return GetTickCount(); } };
struct Args { wchar_t* name; int a,b,c,d,e; };
// FUNCTION: 0x00897960
void CEzLcd::Update() {
 if (unk300) {
  for (std::vector<CEzLcdPage*>::iterator it=pages.begin(); it!=pages.end(); ++it)
   lcdOutput.AddScreen(*it);
  lcdOutput.Reset(); lcdOutput.LockScreen(page);
  int a,b; if (unk328) { a=unk328->a; b=unk328->b; } else { a=0; b=0; }
  Args args; args.name=name; args.a=unk32C; args.b=unk330; args.c=a; args.d=b;
  int result=lcdOutput.FUN_00898C40((int*)&args,0);
  unk300=0; unk304=result>=0;
 }
 if (unk304) {
  for(int i=0;i<4;++i) (&unk318)[i]=(&unk308)[i];
  if (unk338 != (int)0x80000000) {
   static DWORD last=TimerInit();
   DWORD now=GetTickCount();
   if (now-last>2000) { FUN_00897530(unk338); last=now; }
  }
  lcdOutput.vf70(GetTickCount()); lcdOutput.vf6c();
 }
}







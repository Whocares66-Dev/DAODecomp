#pragma pointers_to_members(full_generality, multiple_inheritance)
class OnlineFeatures; typedef void (OnlineFeatures::*MemberCallback)(void*, int);
struct List { List* next; List* prev; void FUN_0043A8C0(); };
struct FeslFields { int data[16]; }; struct FUN_00424420_Type { int data[16]; FUN_00424420_Type(); }; struct FUN_004244C0_Class { void Init(); };
struct FUN_00433700_Class { void FUN_00433700(FeslFields*, OnlineFeatures*, MemberCallback, int, int); };
struct Service { virtual FUN_00433700_Class* request(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void fill(FeslFields*, int, int, int, int, int); };
struct Manager { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11(); virtual void f12(); virtual void f13(); virtual void f14(); virtual int* errors(); virtual void f16(); virtual void f17(); virtual void f18(); virtual void f19(); virtual void f20(); virtual void f21(); virtual void f22(); virtual void f23(); virtual Service* service(); };
struct State { virtual void f0(); virtual void f1(); virtual int status(); };
extern Manager* DAT_00C1D9E4;
State* FUN_0041E260();
int __fastcall FUN_00437650(int*, int, int);
typedef void (__thiscall *Callback)(void*, int);
void __fastcall FUN_00438090(int*, int, Callback, int);
void FUN_00431FE0();

struct OnlineFeatures { char pad0[0x84]; List list; char pad8c[0x14]; int callbacks[16]; void FUN_0043B9A0(void*, int); void FUN_0043C740(int,int,int,int); };
// Clears the list and starts a Fesl request when the service is available.
// FUNCTION: 0x0043C740
void OnlineFeatures::FUN_0043C740(int a, int b, int c, int d) {
 List* p = &list; p->FUN_0043A8C0(); p->next = p; p->prev = p;
bool ready = false; if (FUN_0041E260()) { if (FUN_0041E260()->status() == 5) ready = true; else if (FUN_0041E260()->status() == 4) ready = true; } if (!ready) { int* err = DAT_00C1D9E4->errors(); ((void (__thiscall *)(int*, Callback, int))FUN_00438090)(callbacks,(Callback)FUN_00431FE0,((int (__thiscall *)(int*, int))FUN_00437650)(err,-707)); return; } FUN_00424420_Type storage; FeslFields& fields = *(FeslFields*)&storage; DAT_00C1D9E4->service()->fill(&fields,a,b,c,d,0); DAT_00C1D9E4->service()->request()->FUN_00433700(&fields,this,&OnlineFeatures::FUN_0043B9A0,0,10000); ((FUN_004244C0_Class*)&fields)->Init();
}

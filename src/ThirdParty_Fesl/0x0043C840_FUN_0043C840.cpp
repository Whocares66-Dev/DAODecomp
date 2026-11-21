#pragma pointers_to_members(full_generality, multiple_inheritance)
struct List { List* next; List* prev; void FUN_0043A8C0(); };
struct FUN_00424420_Type { int data[16]; FUN_00424420_Type(); };
struct FUN_004244C0_Class { void Init(); };
struct FeslFields;
struct OnlineFeatures;
typedef void (OnlineFeatures::*MemberCallback)(void*, int);
struct FUN_00433700_Class { void FUN_00433700(FeslFields*, OnlineFeatures*, MemberCallback, int, int); };
struct Service {
 virtual FUN_00433700_Class* request();
 virtual void unk4(); virtual void unk8();
 virtual void build(FUN_00424420_Type*, int, int, int, int, int);
};
struct Errors;
struct Manager {
 virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c(); virtual void v30(); virtual void v34(); virtual void v38(); virtual Errors* errors(); virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4c(); virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5c(); virtual Service* service();
};
struct State { virtual void v0(); virtual void v4(); virtual int status(); };
extern State* FUN_0041E260();
extern Manager* DAT_00C1D9E4;
typedef void (__thiscall *Callback)(void*, int);
struct Errors { int FUN_00437650(int); };
struct Callbacks { void FUN_00438090(Callback, int); };
extern void FUN_00431FE0();
struct OnlineFeatures {
 char pad0[0x84]; List list; char pad8c[0x14]; Callbacks callbacks;
 void FUN_0043BBD0(void*, int);
 void FUN_0043C840(int, int, int, int);
};
// Clears the pending list and dispatches an online request or an error callback.
// FUNCTION: 0x0043C840
void OnlineFeatures::FUN_0043C840(int a, int b, int c, int d) {
 List* p = &list; p->FUN_0043A8C0(); p->next = p; p->prev = p;
 bool ready = false;
 if (FUN_0041E260()) {
  if (FUN_0041E260()->status() == 5) ready = true;
  else if (FUN_0041E260()->status() == 4) ready = true;
 }
 if (!ready) {
  Errors* errors = DAT_00C1D9E4->errors();
  int e = errors->FUN_00437650(-0x2c3);
  callbacks.FUN_00438090((Callback)FUN_00431FE0, e);
  return;
 }
 {
  FUN_00424420_Type fields;
  DAT_00C1D9E4->service()->build(&fields, a, b, c, d, 0);
  DAT_00C1D9E4->service()->request()->FUN_00433700((FeslFields*)&fields, this, &OnlineFeatures::FUN_0043BBD0, 0, 10000);
  ((FUN_004244C0_Class*)&fields)->Init();
 }
}





#include <string.h>
struct List { List* next; List* prev; ~List(); };
struct FeslFields { int data[16]; void* FUN_00424460(unsigned char*, int); };
struct FUN_004244C0_Class { int data[16]; void Init(); };

void FUN_00437B40(); void FUN_00439050();
struct Callback { void (*fn)(); void* self; unsigned words[4];
 __forceinline Callback(void* target, const void* method, unsigned size) {
  memset(words,0,sizeof(words)); fn=FUN_00437B40;self=target;memcpy(words,method,size);
 }
};
struct FUN_00420FF0 { bool Add(unsigned, Callback, unsigned); };
void FUN_00437B40(); void FUN_00439050();
struct Timer { virtual void v0(); virtual void v1(); virtual void Add(FeslFields*, Callback*, int, int); };
struct Context { virtual Timer* v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void Send(FeslFields*, void*, void**, int, int, int); };
struct Manager { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual int* v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual Context* v24(); };
struct State { virtual void v0(); virtual void v1(); virtual int v2(); };
extern Manager* DAT_00C1D9E4;
State* FUN_0041E260();
struct ErrorMapper { int FUN_00437650(int); };
struct FUN_00439640_Class { char pad0[0x24]; int unk24; char pad28[0x20]; int unk48; char pad4c[0x1c]; int list[2]; void FUN_00439640(int); };
// Initializes the list and schedules a request or error callback.
// FUNCTION: 0x00439640
void FUN_00439640_Class::FUN_00439640(int arg) {
 List* l = (List*)list; l->~List(); l->next = l; l->prev = l;
 if (!FUN_0041E260()) goto error;
 if (FUN_0041E260()->v2() != 5 && FUN_0041E260()->v2() != 4) goto error;
 goto success;
error:
 {
  Timer* timer = DAT_00C1D9E4->v24()->v0();
  ErrorMapper* mapper = (ErrorMapper*)DAT_00C1D9E4->v15();
  int code = mapper->FUN_00437650(-0x2c3);
  void (*method)()=FUN_00439050; Callback cb(this, &method, sizeof(method));
  ((FUN_00420FF0*)((char*)timer+0x33d4))->Add(code, cb, 0);
 return; }
success:
 {
  int buffer[64]; FeslFields fields; fields.FUN_00424460((unsigned char*)buffer,256);
  void* p = &unk24;
  DAT_00C1D9E4->v24()->Send(&fields, &unk48, &p, 1, arg, 0);
  Timer* timer = DAT_00C1D9E4->v24()->v0();
  void (*method)()=FUN_00439050;
  timer->Add(&fields, &Callback(this, &method, sizeof(method)), 0, 10000);
  ((FUN_004244C0_Class*)&fields)->Init();
 }
}



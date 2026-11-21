#include <string.h>
#include <stdio.h>
struct FeslFields { int data[16]; void* FUN_00424460(unsigned char*, int); };
struct FUN_004244C0_Class { void Init(); };
struct Holder { void FUN_00433A90(); };
struct Event { int a,b,c,d; char e; };
struct FUN_00433B10_Class { virtual void v0(); virtual void OnEvent(int, Event*); char pad[0x7c-4]; Holder* holder; char pad80[4]; char unk84; char pad85[0x128-0x85]; char unk128; char unk129; char unk12a; void FUN_00433B10(int, int, int, char*); };
struct Result { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(void*); };
struct Service { virtual Result* v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(FeslFields*, int, char*); };
struct Manager { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual Service* v27(); };
extern Manager* DAT_00C1D9E4;
// Records an error and notifies the receiver.
// FUNCTION: 0x00433B10
void FUN_00433B10_Class::FUN_00433B10(int a, int b, int c, char* message) {
 if (!unk128) {
  unk128 = 1;
  Service* service = DAT_00C1D9E4->v27();
  if (service) {
   int bufferStorage[64]; unsigned char* buffer=(unsigned char*)bufferStorage; buffer[0]=0; memset(buffer+1,0,255);
   FeslFields fields; fields.FUN_00424460(buffer,256);
   int textStorage[32]; char* text=(char*)textStorage;
   if (!*message) { text[0]=0; memset(text+1,0,127); sprintf(text,"ErrType=%d ErrCode=%d",b,a); service->v5(&fields,c,text); }
   else service->v5(&fields,c,message);
   service->v0()->v3(&fields);
   ((FUN_004244C0_Class*)&fields)->Init();
  }
  Event event; event.c=a; unk84=0; event.a=0; event.b=b; event.d=0; event.e=0; OnEvent(0x12,&event); holder->FUN_00433A90(); unk12a=0;
 }
}



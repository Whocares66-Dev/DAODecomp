#include <stdio.h>
#include <string.h>
class TagFieldOwner { public: char pad[0x20]; int error; };
namespace Fesl { class FeslDateTime { public: virtual void f0(); int data[2]; }; }
struct Context { TagFieldOwner* owner; int theaterIp[16], messengerIp[16], addressRemapping[256]; int theaterPort, messengerPort, timeout; Fesl::FeslDateTime date; Context(TagFieldOwner*); };
Context* __fastcall FUN_004227E0(Context*, void*, TagFieldOwner*);
void __fastcall FUN_00422E30(char*, void*, const char*);
void FUN_00422CF0(char*, TagFieldOwner*);
struct FeslWrapper { virtual void f0(); virtual void f1(); virtual void f2(); virtual void* f3(); void FUN_00433E30(int,int,int,const char*); };
struct FeslTime { virtual void f0(); virtual void f1(); virtual void f2(); virtual void format(char*,int); };
struct FeslService { virtual void f00(); virtual void f01(); virtual void f02(); virtual void f03(); virtual void f04(); virtual void f05(); virtual void f06(); virtual void f07(); virtual void f08(); virtual void f09(); virtual void f10(); virtual void f11(); virtual void f12(); virtual void f13(); virtual void f14(); virtual void f15(); virtual void f16(); virtual void f17(); virtual void f18(); virtual void f19(); virtual void f20(); virtual void f21(); virtual void f22(); virtual void f23(); virtual void f24(); virtual void f25(); virtual void f26(); virtual void f27(); virtual FeslTime* f28(); virtual FeslTime* f29(); virtual __int64 f30(); virtual void f31(); virtual void f32(); virtual void f33(); virtual void f34(); virtual void f35(void*); void FUN_00433E30(int,int,int,const char*); };
extern FeslService* DAT_00C1DA20;
struct Log { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void __cdecl f5(int,const char*,...); };
extern Log* DAT_00C1D9E8;
struct FeslConnection { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(char*,int); virtual void f6(char*,int); virtual void f7(); virtual void f8(); virtual void f9(); virtual void f10(char*); };
struct FeslTimer { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(int); };
struct FeslState { char pad0[4]; FeslConnection* connection; char pad8[0xd4]; FeslTimer* timer; };
struct FeslManager { virtual void f0(); virtual void f1(); virtual void f2(int,int); };
__forceinline void Notify(FeslManager* m) { m->f2(4,0); }
struct FeslRoot { char pad[0x33c0]; FeslManager* manager; };
struct FeslHandler { virtual FeslRoot* f0(); FeslWrapper wrapper; char pad[8]; bool initialized, enabled; void FUN_0042C050(TagFieldOwner*); };
#pragma pack(push,1)
struct TimeBuffer { char first; int a,b,c,d,e,f,g; short h; char last; }; struct DiffBuffer { char first; int data[16]; }; struct RemapBuffer { int data[25]; void FUN_00422E30(const char*); };
#pragma pack(pop)
// Applies connection settings from a successful hello transaction.
// FUNCTION: 0x0042C050
void FeslHandler::FUN_0042C050(TagFieldOwner* fields) {
 FeslState* state = (FeslState*)wrapper.f3();
 if (fields->error == 0) {
  Context context(fields);
  DAT_00C1DA20->f35(&context.date);
  FeslConnection* connection=state->connection;
  connection->f5((char*)context.theaterIp,context.theaterPort);
  connection->f6((char*)context.messengerIp,context.messengerPort);
  RemapBuffer remapBuf; char* remap = (char*)remapBuf.data; remap[0]=0; remap[33]=0; remap[66]=0;
  remapBuf.FUN_00422E30(""); FUN_00422CF0(remap,fields);
  state->connection->f10(remap);
  state->timer->f6(context.timeout*1000);
  if (enabled && !initialized) { FeslRoot* root = f0(); FeslManager* m=root->manager; m->f2(4,0); }
  TimeBuffer local; TimeBuffer utc; memset(&local.a,0,31); memset(&utc.a,0,31); local.first=0; utc.first=0; DiffBuffer diffBuf; diffBuf.first=0; memset(diffBuf.data,0,64); char* diff = (char*)&diffBuf;
  DAT_00C1DA20->f29()->format((char*)&local,32);
  DAT_00C1DA20->f28()->format((char*)&utc,32);
  sprintf(diff,"%I64d",DAT_00C1DA20->f30());
  DAT_00C1D9E8->f5(128,"Adjusted Local Time (Local Timezone): %s\n",&local);
  DAT_00C1D9E8->f5(128,"Adjusted Local Time (Server Timezone, UTC): %s\n",&utc);
  DAT_00C1D9E8->f5(128,"Time Difference (Seconds): %s\n",diff);
  initialized=true;
 } else DAT_00C1DA20->FUN_00433E30(fields->error,2,5,"Hello txn is in error.");
}





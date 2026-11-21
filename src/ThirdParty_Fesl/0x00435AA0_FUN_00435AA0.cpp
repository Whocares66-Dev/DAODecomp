#include <stddef.h>
void* FUN_0041E210(size_t);
void FUN_00434FD0();
struct FeslObject { FeslObject(int,int) throw(); static __forceinline void* operator new(size_t n) throw() { return FUN_0041E210(n); } char data[0x1b8]; };
struct Owner { };
int __fastcall FUN_00433370(Owner*);
struct FeslHolder {
 FeslHolder(FeslObject*) throw();
 virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual int v36();
 Owner* owner; char pad[0x38]; int unk40;
};
struct FeslDerived : FeslHolder { static __forceinline void* operator new(size_t n) throw() { return FUN_0041E210(n); }
 FeslDerived(FeslObject* p) throw():FeslHolder(p) {}
 char extra[0xa8-sizeof(FeslHolder)]; };
struct Info { char pad[0x24]; int unk24; };
struct Provider { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual Info* v5(); void FUN_004299C0(const char*); };
struct Logger { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(int); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual int v12(); };
struct State { char pad[0xd4]; void* unkD4; };
extern FeslHolder* DAT_00C1DA20;
extern Provider* DAT_00C1DA08;
extern State* DAT_00C1D9E4;
extern Logger* PTR_DAT_00BF1DEC;
void __fastcall FUN_004299C0(Provider*, void*, const char*);
void __fastcall FUN_00423840(void*);
namespace DirtySDK { void SocketControl(int,int,int,int,int); }
struct Local { virtual ~Local(); };
__forceinline Logger* GetLogger() { static Local x; return PTR_DAT_00BF1DEC; }
__forceinline FeslDerived* CreateService(int a,int b) { return new FeslDerived(new FeslObject(a,b)); }
// Initializes the Fesl service and reports its status.
// FUNCTION: 0x00435AA0
int FUN_00435AA0(int a,int b) {
 int result=0;
 if (!DAT_00C1DA20) {
  DAT_00C1DA20=CreateService(a,b);
  if(DAT_00C1DA20) {
   DAT_00C1DA20->v33();
   DAT_00C1DA20->unk40=GetLogger()->v12();
   result=FUN_00433370(DAT_00C1DA20->owner);
   if (!result) {
    if (DAT_00C1DA20->v36() < 0) result=-0x73;
    else {
     Provider* provider=DAT_00C1DA08;
     if (provider->v5()->unk24) { Info* info=provider->v5(); DirtySDK::SocketControl(0,0x6c616472,info->unk24,0,0); }
     DAT_00C1DA08->FUN_004299C0("Logging TitleParameters.");
     void* obj=DAT_00C1D9E4->unkD4;
     if (obj) FUN_00423840(obj);
    }
   }
   if (result != 0) FUN_00434FD0();
  }
 }
 GetLogger()->v7(result);
 return result;
}

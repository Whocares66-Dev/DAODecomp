struct CallbackTarget; typedef void (CallbackTarget::*Method)(int,int);
struct FeslObject; typedef void (FeslObject::*Callback)(int,int);
struct FeslContainer { void FUN_00437E20(Callback, int, int); };
struct FeslFields { int data[16]; void* FUN_00424460(unsigned char*,int); void Init(); };
struct FUN_00438420_Class { void FUN_00438470(int, CallbackTarget*, Method, int, int); void FUN_00438420(int, CallbackTarget*, Method, unsigned); };
struct FeslInterface;
struct FeslInterfaceTable {
 FUN_00438420_Class* (__thiscall *vf0)(FeslInterface*);
 void* unused[10];
 void (__thiscall *vf2C)(FeslInterface*, FeslFields*,void*,void*,int,int);
};
struct FeslInterface { FeslInterfaceTable* lpVtbl; };
struct Service { virtual void vf0(); virtual void vf4(); virtual int vf8(); };
Service* FUN_0041E260();
struct ManagerPart { int FUN_00437650(int); virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3C(); virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4C(); virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5C(); virtual void v60(); virtual void v64(); virtual int v68(); char pad[0xa0-4]; FeslContainer container; };
struct Manager { virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34(); virtual void v38(); virtual ManagerPart* v3C(); virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4C(); virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5C(); virtual FeslInterface* v60(); };
extern Manager* DAT_00C1D9E4;
__forceinline FUN_00438420_Class* GetDispatcher(FeslInterface* p) { return p->lpVtbl->vf0(p); }


struct CallbackTarget { virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(); virtual bool v1C(); char pad[0x24-4]; int unk24[9]; int unk48; void FUN_0043E340(int,int); };
struct FeslObject { void FUN_00432060(int,int); };
// Dispatches a Fesl request or reports an error.
// FUNCTION: 0x0043F5A0
void __fastcall FUN_0043F5A0(CallbackTarget* self) {
 if (!FUN_0041E260()) goto failure;
 if (FUN_0041E260()->vf8()==5 || FUN_0041E260()->vf8()==4) goto success;
 failure:
 {
  ManagerPart* mgr = DAT_00C1D9E4->v3C();
  int status = mgr->FUN_00437650(-707);
  ManagerPart* part = DAT_00C1D9E4->v3C();
  part->container.FUN_00437E20(&FeslObject::FUN_00432060, (int)self, status);
  return;
 }
success:
 {
  if (!self->v1C()) {
   FUN_00438420_Class* p = GetDispatcher(DAT_00C1D9E4->v60());
   ManagerPart* mgr = DAT_00C1D9E4->v3C();
   p->FUN_00438420(mgr->FUN_00437650(-717), self, &CallbackTarget::FUN_0043E340, 0);
   return;
  }
  int buffer[64]; FeslFields fields;
  fields.FUN_00424460((unsigned char*)buffer,256);
  int* ptr = self->unk24;
  ManagerPart* part = DAT_00C1D9E4->v3C();
  FeslInterface* iface = DAT_00C1D9E4->v60();
  void (__thiscall *&request)(FeslInterface*, FeslFields*,void*,void*,int,int) = iface->lpVtbl->vf2C;
  request(iface, &fields, &self->unk48, &ptr, 1, part->v68());
  GetDispatcher(DAT_00C1D9E4->v60())->FUN_00438470((int)&fields, self, &CallbackTarget::FUN_0043E340, 0, 10000);
  fields.Init();
 }
}




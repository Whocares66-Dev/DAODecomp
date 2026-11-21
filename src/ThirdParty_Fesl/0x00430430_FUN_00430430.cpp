struct FeslBuf { char pad[0x1c]; int unk1C, unk20, unk24, unk28; void Reset(); };
struct FeslEntry { int id, state; char pad8[0x30]; FeslBuf* response; char pad3C[0x1c]; int unk58; };
struct Provider { virtual void f0(); virtual int f1(); };
struct Interface { virtual void f0(); virtual void f1(FeslBuf*, int); virtual void f2(); virtual void f3(); virtual void f4(); virtual int f5(int,FeslBuf*); virtual int f6(FeslBuf*,int,int); };
struct Service { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual int f9(FeslBuf*,int); };
struct Clock { void** vtable; };
struct State { virtual void f0(); virtual void f1(); virtual int f2(); };
extern Clock PTR_PTR_00bf1dd4;
extern int DAT_00c1d9e4;
extern State* DAT_00c1da20;
extern Service* FUN_00425C00();
extern void FUN_0042EBD0();
struct FeslContext { char pad0[0x18]; int unk18; char pad1C[4]; int unk20; char pad24[4]; Interface* iface; char pad2C[0x3394]; Provider* provider;
 FeslEntry* FUN_0042FC80(); void FUN_004209F0(FeslEntry*,unsigned); int FUN_0042FB90(FeslBuf*,const char*); void FUN_00425060(FeslEntry*); void FUN_00430430(FeslBuf*,FeslBuf*,unsigned); };
// Starts a transaction and waits for its completion.
// FUNCTION: 0x00430430
void FeslContext::FUN_00430430(FeslBuf* request,FeslBuf* response,unsigned delay) {
 response->Reset();
 if (request->unk20) { response->unk20=-103; return; }
 int kind = request->unk28;
 if (kind != provider->f1()) { response->unk20=-105; return; }
 if (unk18) { response->unk20=-109; return; }
 FeslEntry* entry=FUN_0042FC80();
 entry->response=response;
 FUN_004209F0(entry,delay);
 iface->f1(request,entry->id);
 request->unk24=entry->id;
 response->unk24=entry->id;
 entry->state=1;
 request->unk1C=iface->f6(request,1,0);
 Service* service=FUN_00425C00();
 entry->unk58=service->f9(request,iface->f5(DAT_00c1d9e4,request));
 if (!entry->unk58) { if (FUN_0042FB90(request,"->B")) { response->unk20=-111; return; } } else ++unk20;
 FUN_0042EBD0(); ((void (__thiscall *)(Clock*,int))PTR_PTR_00bf1dd4.vtable[1])(&PTR_PTR_00bf1dd4,10);
 while (DAT_00c1da20->f2()) {
  if (entry->state==2 || entry->state==0) { FUN_00425060(entry); return; }
  FUN_0042EBD0(); ((void (__thiscall *)(Clock*,int))PTR_PTR_00bf1dd4.vtable[1])(&PTR_PTR_00bf1dd4,10);
 }
}


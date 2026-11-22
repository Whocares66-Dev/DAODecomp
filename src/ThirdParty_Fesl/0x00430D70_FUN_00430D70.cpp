#include <string.h>
struct FeslData {
 virtual void f0();
 int unk4; short unk8; short padA; int unkC,unk10,unk14,unk18,unk1C,unk20,unk24,unk28; char unk2C; int unk30,unk34,unk38; char unk3C;
};
void __fastcall FUN_0041F960(FeslData*);
struct FeslBlockList { char pad[12]; void* unkC; unsigned unk10,unk14; int unk18,unk1C,unk20; char pad24[12]; int unk30; char pad34[4]; int unk38; void FUN_0041FCF0(const void*, unsigned); };
struct FeslObject { int unk0,unk4; char pad8[0x30]; FeslBlockList* unk38; void FUN_00422670(FeslData*); void FUN_00422640(FeslData*); };
bool __fastcall FUN_0041D460(FeslObject*);
bool __fastcall FUN_0041D480(FeslObject*);
void __fastcall FUN_00422640(FeslObject*, int, FeslData*);
struct Table00425020 { FeslObject* Find(int); };
struct TagFieldOwner;
struct FUN_00424FC0_Class { bool FUN_00424B90(FeslData*); };
struct Owner { bool FUN_004303C0(FeslData*,int); void FUN_00425060(FeslObject*); };
struct Protocol { virtual void f0(); virtual void f1(); virtual int f2(FeslData*); virtual int f3(FeslData*); virtual void f4(); virtual void f5(); virtual void f6(); virtual bool f7(FeslData*); virtual bool f8(FeslData*); };
struct Logger { void** vtable; }; extern Logger* DAT_00C1D9E8;
void FUN_0042F070(int*, const char*);
struct FeslReceiver { char pad[0x14]; int unk14; char pad18[12]; Protocol* unk24; void FUN_00430D70(int*); };
// Processes an incoming FESL transaction and its payload.
// FUNCTION: 0x00430D70
void FeslReceiver::FUN_00430D70(int* msg) {
 int payload = msg[2];
 FeslData data;
 data.unk4=0; data.unk8=0; data.unkC=0; data.unk14=0; data.unk10=0; data.unk24=0; data.unk20=0; data.unk1C=0; data.unk18=0; data.unk28=4; data.unk2C=0; data.unk34=0; data.unk30=0; data.unk38=0; data.unk3C=0;
 FUN_0041F960(&data);
 data.unkC=payload; data.unk38=1; data.unk10=msg[3]; data.unk1C=msg[1]; data.unk18=msg[0]; data.unk4=msg[6]; data.unk8=*(short*)(msg+7);
 data.unk20=unk24->f3(&data);
 int key=unk24->f2(&data); data.unk24=key;
 if (unk24->f8(&data)) {
   if (!((Owner*)((char*)this-4))->FUN_004303C0(&data,key)) FUN_0042F070(msg,"<-[bad]");
 } else if (key && !unk24->f7(&data)) {
   Owner* owner=(Owner*)((char*)this-4);
   FeslObject* entry=((Table00425020*)owner)->Find(key);
   if (!entry) {
    FUN_0042F070(msg,"<-U");
    if (!((FUN_00424FC0_Class*)owner)->FUN_00424B90(&data)) ((void (__cdecl *)(Logger*,int,const char*,...))DAT_00C1D9E8->vtable[5])(DAT_00C1D9E8,0,"Error: Unknown inbound txn (tid %d not found).  Dropping txn...\n",key);
   } else if (entry->unk38) {
    FUN_0042F070(msg,"<-B");
    entry->unk38->unk1C=data.unk1C; entry->unk38->unk18=data.unk18; entry->unk38->unk20=data.unk20;
    FeslBlockList* block=entry->unk38;
    if (!block->unk38) block->FUN_0041FCF0((void*)msg[2],msg[3]);
    else if (block->unk10 < (unsigned)msg[3]) { if (block->unk30) block->FUN_0041FCF0((void*)msg[2],msg[3]); else block->unk20=-100; }
    else { block->unk14=msg[3]; memcpy(entry->unk38->unkC,(void*)msg[2],msg[3]); }
    entry->unk4=2;
   } else {
    FUN_0042F070(msg,FUN_0041D460(entry)?"<-N":"<-O");
    if (FUN_0041D460(entry)) { ++unk14; entry->FUN_00422640(&data); --unk14; }
    else if (FUN_0041D480(entry)) { ++unk14; entry->FUN_00422670(&data); --unk14; }
    owner->FUN_00425060(entry);
   }
 } else { FUN_0042F070(msg,"<-A"); ((FUN_00424FC0_Class*)((char*)this-4))->FUN_00424B90(&data); }
 FUN_0041F960(&data);
}




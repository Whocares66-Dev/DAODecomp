#include <string.h>
namespace Fesl { struct Allocator { static int GetInstance(); virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void* v1c(int,int); }; }
struct FeslFields { int data[16]; void* FUN_00424460(unsigned char*, int); };
struct FUN_004244C0_Class { void Init(); };
struct RecordData { char text[64]; int unk40, unk44; char unk48; char pad[3]; void FUN_00431710(int,int); };
struct FUN_00435730_Class;
void FUN_00431FA0();
#pragma pointers_to_members(full_generality, multiple_inheritance)
typedef void (FUN_00435730_Class::*Method)();
struct MethodStorage { int pad0[2]; int data[4]; MethodStorage(Method m) { memset(data,0,sizeof(data)); memcpy(data,&m,sizeof(m)); } };
struct Callback { void (*fn)(); void* self; union { Method method; int data[4]; }; Callback(FUN_00435730_Class* p, Method m) { MethodStorage storage(m); fn=FUN_00431FA0; self=p; memcpy(data,storage.data,sizeof(data)); } };
struct Service { virtual void v00(); virtual void v04(); virtual void v08(FeslFields*, const Callback&, int, int); };
struct Intermediate { virtual Service* v00(); };
struct Handler { virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c(); virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3c(); virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4c(); virtual void v50(); virtual void v54(FeslFields*, RecordData*); };
struct Manager { virtual void v00(); virtual Intermediate* v04(); char pad[0x68]; Handler* handler; };
struct Context { char pad[0x80]; Manager* manager; };
struct FUN_00435730_Class { int unk00; Context* context; int unk08,unk0c; RecordData* record; int unk14,unk18; void FUN_00434880(); void FUN_00435730(RecordData*); };
// Copies a record and submits a request with a callback.
// FUNCTION: 0x00435730
void FUN_00435730_Class::FUN_00435730(RecordData* input) {
    int buffer[32];
    FeslFields request;
    request.FUN_00424460((unsigned char*)buffer,128);
    RecordData* allocated = (RecordData*)((Fesl::Allocator*)Fesl::Allocator::GetInstance())->v1c(0x4c,0);
    record = allocated;
    if (allocated) { allocated->unk40=0; allocated->unk44=0; allocated->unk48=0; allocated->text[0]=0; }
    RecordData* dst=record;
    if (!input) dst->text[0]=0; else strncpy(dst->text,input->text,64);
    dst->unk48=input->unk48;
    dst->FUN_00431710(input->unk40,input->unk44);
    context->manager->handler->v54(&request,input);
    Method m=&FUN_00435730_Class::FUN_00434880;
    Service* service=context->manager->v04()->v00();
    service->v08(&request,Callback(this,m),0,10000);
    unk18=request.data[9];
    ((FUN_004244C0_Class*)&request)->Init();
}


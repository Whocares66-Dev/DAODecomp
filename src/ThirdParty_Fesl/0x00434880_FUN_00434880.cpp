struct RecordData { int text[16]; int unk40, unk44; char unk48; char pad1, pad2, pad3; void FUN_00431710(int,int); };
struct CopyRecord { int kind; RecordData data; CopyRecord* FUN_00433760(const RecordData*); };
struct Stub { unsigned GetDword_0x20(); };
struct Context { virtual void v00(); virtual void v04(int, CopyRecord*); char pad[0x2c]; int unk30[16]; int* unk70; };
__forceinline int* dispatch(Context* c) { return c->unk70 ? c->unk70 : c->unk30; }
typedef void (__thiscall *Callback)(void*, int);
void __fastcall FUN_00432070(void*, int, int);
void __fastcall FUN_00438090(int* self, int, Callback callback, int arg)
{
    void** end = (void**)self[2];
    ++self[15];
    for (void** p = (void**)self[1]; p != end; ++p) {
        if (*p) callback(*p, arg);
    }
    if (self[14]) callback((void*)self[14], arg);
    --self[15];
}

typedef void (__thiscall *DispatchFn)(int*, Callback, int);
int FUN_0041E7E0(int,int,int);
__forceinline void invoke(int* p, int code, Callback cb) { ((DispatchFn)FUN_00438090)(p,cb,code); }
struct FUN_00435730_Class { int unk00; Context* context; int unk08,unk0c; RecordData* record; int unk14,unk18; void FUN_00434880(Stub*, int); };
// Handles a request result and dispatches it to the context.
// FUNCTION: 0x00434880
void FUN_00435730_Class::FUN_00434880(Stub* result, int unused) {
    unk18=0;
    unsigned code=result->GetDword_0x20();
    if (!code) { context->v04(12,0); return; }
    if (code==0xa0 && record->unk48) {
        CopyRecord copy;
        copy.FUN_00433760(record);
        context->v04(13,&copy);
        copy.data.FUN_00431710(0,0);
        return;
    }
    Context* c=context;
    if (code==0xa0 || code==0xa3) FUN_0041E7E0(0x41434354,0x45525252,code);
    int* p=dispatch(c);
    ((DispatchFn)FUN_00438090)(p,(Callback)FUN_00432070,code);
}








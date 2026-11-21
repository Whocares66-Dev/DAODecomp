struct RefObj { int pad[3]; volatile int refs; void FUN_009802B0(); };
struct FUN_009804B0Receiver { RefObj* FUN_009804B0(const char*); RefObj* FUN_009804E0(const wchar_t*); };
#pragma pack(push, 4)
struct Value { unsigned char type; char pad[3]; union { unsigned char b; double n; RefObj* obj; }; void FUN_00983360(); };
#pragma pack(pop)
struct Input { unsigned type; int pad; union { unsigned char b; double n; const char* s; const wchar_t* w; }; };
struct ContextData { int pad[0x23c/4]; FUN_009804B0Receiver receiver; };
struct Context { int pad[0x9d4/4]; ContextData* data; void FUN_0094E7A0(Input*, Value*); };
// Converts an input value into a Scaleform value.
// FUNCTION: 0x0094E7A0
void Context::FUN_0094E7A0(Input* in, Value* out) {
 switch(in->type) {
 case 0: out->FUN_00983360(); out->type=0; return;
 case 2: { unsigned char b=in->b; out->FUN_00983360(); out->b=b; out->type=2; return; }
 case 1: out->FUN_00983360(); out->type=1; return;
 case 3: { double n=in->n; if(out->type>=5) out->FUN_00983360(); out->n=n; out->type=3; return; }
 case 4: {
 RefObj* p=data->receiver.FUN_009804B0(in->s);
 ++p->refs;
 if(out->type>=5) out->FUN_00983360();
 out->type=5; out->obj=p; ++p->refs;
 if(--p->refs==0) p->FUN_009802B0();
 break; }
 case 5: {
 const wchar_t* w=in->w; RefObj* p=data->receiver.FUN_009804E0(w);
 ++p->refs;
 if(out->type>=5) out->FUN_00983360();
 out->type=5; out->obj=p; ++p->refs;
 if(--p->refs==0) p->FUN_009802B0();
 break; }
 }
}


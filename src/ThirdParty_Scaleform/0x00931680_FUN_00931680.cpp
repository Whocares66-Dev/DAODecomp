struct GASValue { int unk0,unk4,unk8; void FUN_00980BA0(void*, unsigned char); GASValue(); };
inline GASValue::GASValue() { FUN_00980BA0(0, 0); }
struct GASFnCall { virtual ~GASFnCall(); int unk4,unk8; GASValue unkC; int unk18,unk1C,unk20; GASFnCall(int,int,int,int,int); };
// Initializes the call state and its arguments.
// FUNCTION: 0x00931680
GASFnCall::GASFnCall(int a,int b,int c,int d,int e) : unk4(a), unk8(b) { unk18=c; unk1C=d; unk20=e; }

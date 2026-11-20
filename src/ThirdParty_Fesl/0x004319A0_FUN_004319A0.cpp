struct FeslDateTime { int data[3]; FeslDateTime(); __int64 ToTime64(); void FUN_0041D9F0(int,int,int,int,int,int); };

__int64 FUN_00420D40();
struct Owner { int pad[0x28]; __int64 unkA0; void FUN_004319A0(int,int,int,int,int,int); };
// FUNCTION: 0x004319A0
void Owner::FUN_004319A0(int a, int b, int c, int d, int e, int f) {
 FeslDateTime date;
 date.FUN_0041D9F0(a,b,c,d,e,f);
 __int64 value = date.ToTime64() - FUN_00420D40();
 unkA0 = value;
}

namespace std { class wstring { public: int pad[7]; wstring(const wchar_t*); ~wstring(); }; }
namespace ECBase { template<class T> class ECDynArray { public: int unk[4]; ECDynArray(const ECDynArray&); }; }
struct Value { int unk0, unk4, unk8, unkC, unk10; ECBase::ECDynArray<std::wstring> array; };
struct FUN_00848CD0_Type {
 int unk0, unk4, unk8;
 Value unkC;
 unsigned char unk30, unk31;
 FUN_00848CD0_Type(int a,int b,int c,const Value& value,unsigned char flag);
};
// Copies the arguments and the composite value into the object.
// FUNCTION: 0x00848CD0
FUN_00848CD0_Type::FUN_00848CD0_Type(int a,int b,int c,const Value& value,unsigned char flag):unk0(a),unk4(b),unk8(c),unkC(value),unk30(flag),unk31(0) {}

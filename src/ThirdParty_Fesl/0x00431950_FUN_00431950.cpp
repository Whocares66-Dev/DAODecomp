namespace Fesl {
struct FeslDateTime { int pad[3]; FeslDateTime(); __int64 ToTime64(); void FUN_0041DB20(__int64); };
struct FeslOwner { int pad[40]; __int64 unkA0; void FUN_00431950(FeslDateTime*); };
}
__int64 FUN_00420D40();
// Computes the difference between the supplied date and the current time.
// FUNCTION: 0x00431950
void Fesl::FeslOwner::FUN_00431950(FeslDateTime* other) {
    FeslDateTime local;
    local.FUN_0041DB20(FUN_00420D40());
    unkA0 = other->ToTime64() - local.ToTime64();
}

struct ScaleformOwnerStub { void FUN_009DB780(float, float); };
struct FUN_00969260_This { int pad[109]; ScaleformOwnerStub* unk1B4; void FUN_00966B30(int); void FUN_0097B310(); void FUN_00969260(float, float); };
float FUN_00920110(float);
// Converts two coordinates and forwards them to the object at +0x1b4.
// FUNCTION: 0x00969260
void FUN_00969260_This::FUN_00969260(float a, float b) {
    FUN_00966B30(0);
    unk1B4->FUN_009DB780(FUN_00920110(a), FUN_00920110(b));
    FUN_0097B310();
}

namespace OC3Ent { class Face {
public:
    static void FUN_00A08590();
    static void FUN_00A09BB0();
    static void FUN_00A0B4D0();
    static void FUN_00A0DD80();
    static void FUN_00A0FE40();
    static void FUN_00A12960();
    static void FxSDKShutdown();
}; }
// FUNCTION: 0x00A09F50
void OC3Ent::Face::FxSDKShutdown() {
    FUN_00A0B4D0();
    FUN_00A0FE40();
    FUN_00A12960();
    FUN_00A09BB0();
    FUN_00A0DD80();
    FUN_00A08590();
}

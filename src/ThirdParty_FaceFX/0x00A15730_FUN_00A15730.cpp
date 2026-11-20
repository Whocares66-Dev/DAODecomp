namespace OC3Ent { namespace Face { void FxFree(void*, int); } }
// FUNCTION: 0x00A15730
void __fastcall FUN_00A15730(int* self) {
    OC3Ent::Face::FxFree((void*)self[1], self[2] * 4);
    self[1] = 0;
    self[3] = 0;
    self[2] = 0;
}

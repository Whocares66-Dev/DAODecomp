struct FUN_00984F40_Object { int pad0[10]; unsigned char unk28; void* Get(); };
extern int DAT_00B4EFF0;
extern int DAT_00AE4128;

// Returns one of two data addresses based on bit 1 at object offset 0x28.\n// FUNCTION: 0x00984F40
void* FUN_00984F40_Object::Get() { return (unk28 & 2) ? (void*)&DAT_00B4EFF0 : (void*)&DAT_00AE4128; }

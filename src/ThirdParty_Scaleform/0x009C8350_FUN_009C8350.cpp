typedef struct { void FUN_00920370(void*, const char*, void*); } PropertyRegistrar;
// Registers color transform multiplier and offset properties.
// FUNCTION: 0x009C8350
void FUN_009C8350(char* a, char* b, char* c)
{
    a += 0x78;
    PropertyRegistrar* registrar = (PropertyRegistrar*)(b + 0x10);
    registrar->FUN_00920370(a, "redMultiplier", c);
    registrar->FUN_00920370(a, "greenMultiplier", c + 0x10);
    registrar->FUN_00920370(a, "blueMultiplier", c + 0x20);
    registrar->FUN_00920370(a, "alphaMultiplier", c + 0x30);
    registrar->FUN_00920370(a, "redOffset", c + 0x40);
    registrar->FUN_00920370(a, "greenOffset", c + 0x50);
    registrar->FUN_00920370(a, "blueOffset", c + 0x60);
    registrar->FUN_00920370(a, "alphaOffset", c + 0x70);
}



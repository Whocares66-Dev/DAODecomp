float FUN_00915B20(float);
struct DataC4 { char pad[0x26]; unsigned short unk26; };
struct DataCC { char pad[0x10]; float unk10; };
struct Data0 { char pad[0x14a]; unsigned short unk14A; char pad14c[2]; unsigned char unk14E; };
struct Context { Data0* unk0; char pad[0xc0]; DataC4* unkC4; char padC8[4]; DataCC* unkCC; };
// Computes a scaled value from the context's two optional multipliers.
// FUNCTION: 0x00991330
float __fastcall FUN_00991330(Context* p) {
    unsigned storage;
    float& result = reinterpret_cast<float&>(storage);
    result = FUN_00915B20((float)p->unkC4->unk26);
    if (p->unkCC->unk10 != 1.0f) result *= p->unkCC->unk10;
    if (p->unk0->unk14E & 4) result *= FUN_00915B20((float)p->unk0->unk14A);
    return result;
}

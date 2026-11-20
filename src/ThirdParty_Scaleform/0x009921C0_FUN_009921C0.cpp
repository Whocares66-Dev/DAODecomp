struct Fields {
 volatile int unk0, unk4, unk8, unkC; volatile float unk10; int unk14, unk18, unk1C, unk20, unk24, unk28; volatile int unk2C; int unk30, unk34, unk38, unk3C; volatile float unk40, unk44, unk48; int unk4C[8]; int unk6C, unk70; volatile short unk74; int unk78, unk7C, unk80, unk84, unk88, unk8C, unk90, unk94, unk98, unk9C; volatile float unkA0; volatile char unkA4, unkA5; int unkA8;
};
struct Embedded { void FUN_00987890(int, int); };
// Initializes a Scaleform object and its embedded data.
// FUNCTION: 0x009921C0
Fields* __fastcall FUN_009921C0(Fields* p, int, int a, int b) {
 p->unk0=0; p->unk4=0; p->unk10=0.0; p->unk8=0; p->unkC=0; p->unk14=0; p->unk18=0; p->unk1C=0; p->unk40=0.0; p->unk2C=a; p->unk44=0.0; p->unk48=0.0;
 p->unk20=-1; p->unk24=0; p->unk28=0; p->unk30=b; p->unk34=0; p->unk38=0; p->unk3C=0;
 ((Embedded*)&p->unk4C)->FUN_00987890(b,0);
 p->unk6C=0; p->unk70=0; p->unk74=0; p->unk78=0; p->unk7C=0; p->unk80=0; p->unk84=0; p->unk88=0; p->unk8C=0; p->unk90=0; p->unk94=0; p->unkA0=1.0; p->unk98=0; p->unk9C=0; p->unkA4=0; p->unkA5=0; p->unkA8=0; return p;
}



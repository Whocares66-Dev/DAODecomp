struct ScaleformRef;
struct ScaleformRefOps { void (__fastcall *addRef)(ScaleformRef*); void (__fastcall *release)(ScaleformRef*, int); };
struct ScaleformRef { int unk0, unk4; ScaleformRefOps* unk8; };
struct ScaleformValue { int data[8]; ScaleformValue& FUN_009885E0(const ScaleformValue&); };
void __fastcall FUN_00924950(int*);
struct Data {
 int unk0; int* unk4; int unk8, unkC; float unk10; int unk14, unk18; ScaleformRef* unk1C;
 int unk20,unk24,unk28,unk2C,unk30,unk34,unk38,unk3C; float unk40,unk44,unk48;
 ScaleformValue unk4C; ScaleformRef* unk6C; int unk70; short unk74; int unk78,unk7C,unk80,unk84,unk88,unk8C,unk90,unk94,unk98,unk9C; float unkA0; char unkA4,unkA5; int unkA8;
};
// Copies the fields and updates reference counts.
// FUNCTION: 0x009922D0
Data* __fastcall FUN_009922D0(Data* self, void*, const Data* other) {
 self->unk0=other->unk0;
 int* ref = other->unk4; if(ref) ++*ref;
 if(self->unk4) FUN_00924950(self->unk4);
 self->unk4=other->unk4;
 self->unk8=other->unk8; self->unkC=other->unkC; self->unk10=other->unk10; self->unk14=other->unk14; self->unk18=other->unk18;
 ScaleformRef* ref1 = other->unk1C; if(ref1) ref1->unk8->addRef(ref1);
 if(self->unk1C) self->unk1C->unk8->release(self->unk1C,0);
 self->unk1C=other->unk1C;
 self->unk20=other->unk20; self->unk24=other->unk24; self->unk28=other->unk28; self->unk2C=other->unk2C; self->unk30=other->unk30; self->unk34=other->unk34; self->unk38=other->unk38; self->unk3C=other->unk3C;
 self->unk40=other->unk40; self->unk44=other->unk44; self->unk48=other->unk48;
 self->unk4C.FUN_009885E0(other->unk4C);
 ScaleformRef* ref2 = other->unk6C; if(ref2) ref2->unk8->addRef(ref2);
 if(self->unk6C) self->unk6C->unk8->release(self->unk6C,0);
 self->unk6C=other->unk6C; self->unk70=other->unk70; self->unk74=other->unk74;
 self->unk78=other->unk78; self->unk7C=other->unk7C; self->unk80=other->unk80; self->unk84=other->unk84; self->unk88=other->unk88; self->unk8C=other->unk8C; self->unk90=other->unk90; self->unk94=other->unk94; self->unk98=other->unk98; self->unk9C=other->unk9C;
 self->unkA0=other->unkA0; self->unkA4=other->unkA4; self->unkA5=other->unkA5; self->unkA8=other->unkA8;
 return self;
}


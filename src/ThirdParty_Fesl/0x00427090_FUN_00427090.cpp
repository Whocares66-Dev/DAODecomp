extern int DAT_00AE19D0;
struct FeslObject { int* vtable; int unk04; short unk08; short pad0a; char* unk0c; int unk10, unk14, unk18, unk1c, unk20, unk24, unk2c; char unk30; int unk34, unk38, unk3c; char unk40; void FUN_0041F960(); };
struct FeslReceiver { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(FeslObject*); };
struct FeslOwner { virtual FeslReceiver* f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(FeslObject*); void FUN_00427090(int); };
// Constructs and dispatches a temporary message.
// FUNCTION: 0x00427090
void FeslOwner::FUN_00427090(int) {
 int buffer[8]; FeslObject o;
 o.unk04=0; o.unk08=0; o.unk0c=(char*)buffer; o.vtable=&DAT_00AE19D0; o.unk10=32; o.unk14=0; o.unk24=0; o.unk20=0; o.unk1c=0; o.unk18=0; *(char*)buffer=0; o.unk30=0; o.unk38=0; o.unk34=0; o.unk40=0; o.unk2c=4; o.unk3c=1;
 f8(&o); f0()->f5(&o); o.FUN_0041F960();
}


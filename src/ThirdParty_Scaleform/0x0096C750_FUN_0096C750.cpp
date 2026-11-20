class GASEnvironment {
public:
 virtual void vf();
 void FUN_0096B440();
 void FUN_0096B4F0();
 int pad04;
 int pad08[8];
 char unk28; char pad29[15];
 char unk38; char pad39[15];
 char unk48; char pad49[15];
 char unk58; char pad59[15];
 int unk68, unk6c, unk70, unk74, unk78;
 volatile char unk7c; char pad7d[3]; char unk80; char pad81[3];
 int pad84[8];
 int unka4, unka8, unkac, unkb0, unkb4, unkb8, unkbc;
 volatile char unkc0; char padc1[15];
 volatile int unkd0; char unkd4; char padd5[3]; int unkd8, unkdc, unke0;
 GASEnvironment();
};
// Initializes the environment and its embedded state.
// FUNCTION: 0x0096C750
GASEnvironment::GASEnvironment() {
 ((GASEnvironment*)((char*)this+8))->FUN_0096B440();
 unk28=0; unk38=0; unk48=0; unk58=0;
 unk68=0; unk6c=0; unk70=0; unk74=0; unk78=0; unk7c=0; unk80=0;
 ((GASEnvironment*)((char*)this+0x84))->FUN_0096B4F0();
 unka4=0; unka8=0; unkac=0; unkb0=0; unkb4=0; unkb8=0; unkbc=0; unkc0=10;
 unkd0=0; unkd4=0; unkd8=0; unkdc=0; unke0=0;
}



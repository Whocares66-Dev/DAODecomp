class GASSuperObject {
public:
 char pad0[0x20];
 struct { char pad0[0x10]; struct {
 virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C(); virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C(); virtual void vf20(); virtual void vf24(); virtual void vf28(int a0);
 } unk10; } *unk20;
 void FUN_00939D50(int a0);
};
// Forwards the virtual call at offset 0x28.
// FUNCTION: 0x00939D50
void GASSuperObject::FUN_00939D50(int a0) {  unk20->unk10.vf28(a0); }

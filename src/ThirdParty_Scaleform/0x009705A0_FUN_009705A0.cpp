struct ButtonRecord { char pad[0x44]; unsigned char flags; char pad2[3]; };
struct ButtonData { char pad[0x14]; ButtonRecord* records; unsigned count; };
class GFxButtonCharacter {
public:
 virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(int, float);
 char pad[0x94]; ButtonData* unk98; char pad9c[4]; GFxButtonCharacter** unkA0; char padA4[0x10]; int unkB4;
 void FUN_0097DD20();
 void FUN_009705A0(int, float);
};
// Advances eligible button children for the current state.
// FUNCTION: 0x009705A0
void GFxButtonCharacter::FUN_009705A0(int arg, float time) {
 FUN_0097DD20();
 for (unsigned i = 0; i < unk98->count; ++i) {
  GFxButtonCharacter* child = unkA0[i];
  ButtonRecord* rec = &unk98->records[i];
  if (child) {
   if (unkB4 == 0) { if (rec->flags & 8) goto invoke; }
   else if (unkB4 == 1) { if (rec->flags & 2) goto invoke; }
   else if (unkB4 == 2) { if (rec->flags & 4) goto invoke; }
   continue;
 invoke: child->v26(arg, time);
  }
 }
}

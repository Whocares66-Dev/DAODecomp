struct FxTicker { int unk0; FxTicker* FUN_00A0E350(int); FxTicker* FUN_00A0E3C0(int); };
struct FaceFXObject : FxTicker { int unk4; unsigned short FUN_00A0F520(const char*, unsigned int, unsigned short); };
struct FxNamedObject { int pad[4]; void vfunction4(void*); };
struct FxFaceGraphNode : FxNamedObject {
 int unk10, unk14, unk18, unk1C[3], unk28[2], unk30, unk34, unk38;
 void FUN_00A143A0(FxTicker*);
 void FUN_00A14500(FaceFXObject*);
 void FUN_00A10B20(int);
 void FUN_00A14820(FaceFXObject*);
};
// Serializes the graph node fields according to the archive version.
// FUNCTION: 0x00A14820
void FxFaceGraphNode::FUN_00A14820(FaceFXObject* p) {
 FxNamedObject::vfunction4(p);
 unsigned short version = p->FUN_00A0F520("FxFaceGraphNode", 0, 0);
 int value = unk18;
 ((FxFaceGraphNode*)&unk1C)->FUN_00A143A0(p->FUN_00A0E3C0((int)&unk10)->FUN_00A0E3C0((int)&unk14)->FUN_00A0E350((int)&value));
 unk18 = value;
 if (version >= 1) ((FxFaceGraphNode*)&unk38)->FUN_00A14500(p);
 if (version >= 2) {
  int v = unk30;
  p->FUN_00A0E350((int)&v);
  if (p->unk4 == 0 || p->unk4 == 1) ((FxFaceGraphNode*)&unk28)->FUN_00A10B20(v);
 }
}


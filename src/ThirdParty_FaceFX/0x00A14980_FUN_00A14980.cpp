struct FxNamedObject { void vfunction4(void*); };
struct FxBone : FxNamedObject { int unk8[7]; void vfunction4(void*); };
struct FaceFXObject { FaceFXObject* FUN_00A0E3C0(int); };
struct FxNameArgs { void FUN_00A0F520(const char*, int, int); };
FaceFXObject* FUN_00A1C510(FaceFXObject*, int);
FaceFXObject* FUN_00A1C540(FaceFXObject*, int);
// FUNCTION: 0x00A14980
void FxBone::vfunction4(void* p) {
 FxNamedObject::vfunction4(p);
 ((FxNameArgs*)p)->FUN_00A0F520("FxBone",0,0);
 FUN_00A1C540(FUN_00A1C510(FUN_00A1C540((FaceFXObject*)p, (int)((char*)this + 8)), (int)((char*)this + 0x14)), (int)((char*)this + 0x24));
}

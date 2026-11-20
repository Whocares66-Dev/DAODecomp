class ScaleformObject;
class GFxSprite;
class ScaleformObject {
public:
 virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
 virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
 virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
 virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
 virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
 virtual ScaleformObject* v20(int);
 virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
 virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28();
 virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32();
 virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36();
 virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40();
 virtual void v41(); virtual void v42(); virtual void v43(); virtual char v44();
 void SetFlag(char);
 char pad4[0x88]; unsigned short unk8C;
};
class GFxSprite : public ScaleformObject { public: void FUN_00965420(int); };
// Sets flags for zero, or applies the state from a related object for positive values.
// FUNCTION: 0x00965420
void GFxSprite::FUN_00965420(int value) {
 if (value == 0) { unk8C |= 0x180; return; }
 if (value > 0) {
  ScaleformObject* p = v20(0);
  if (p) SetFlag(p->v44());
 }
}

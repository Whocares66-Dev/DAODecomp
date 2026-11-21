struct Context;
struct Ops { void (__fastcall *attach)(Context*); void (__fastcall *detach)(Context*, int); };
struct Context {
 virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3C(); virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4C(); virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5C(); virtual void v60(); virtual void v64(); virtual void v68(); virtual void v6C(); virtual void v70(); virtual void v74(); virtual void v78(); virtual void v7C(); virtual void v80(); virtual void v84(); virtual void v88(); virtual void v8C(); virtual void v90(); virtual void v94(); virtual bool v98();
 int unk4; Ops* unk8; char padC[0x5c]; unsigned short unk68; char pad6A[0x22]; unsigned short unk8C; char pad8E[0x12a]; Context* unk1B8;
 Context* FUN_00965460(); void FUN_00965490(void*); Context* FUN_009654D0(); void FUN_009665D0(Context*);
};
void __fastcall FUN_00964E90(Context*);
// Updates the linked context and its parent relationship.
// FUNCTION: 0x009665D0
void Context::FUN_009665D0(Context* p) {
 Context* a = FUN_00965460();
 if (a) a->FUN_00965490(0);
 a = FUN_009654D0();
 if (a) a->FUN_009665D0(0);
 if (unk1B8 && !v98()) unk1B8->unk8->detach(unk1B8, 0);
 unk8C &= 0x7fff;
 unk1B8 = p;
 if (p) {
  p->unk8->attach(p);
  unk68 = 0;
  a = p->FUN_009654D0();
  if (a) a->FUN_009665D0(0);
  p->FUN_00965490(this);
 }
 FUN_00964E90(this);
}

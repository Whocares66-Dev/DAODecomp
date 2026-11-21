struct Outer { char pad[0x1c8]; unsigned char flags; };
struct Inner { virtual void v0(); virtual void v1(); virtual int GetType(); Outer* ToOuter(); };
struct FUN_0097C210_Class;
struct Ref { void (__fastcall *AddRef)(FUN_0097C210_Class*); void (__fastcall *Release)(FUN_0097C210_Class*, int); };
struct FUN_0097C210_Class {
 virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
 char pad04[4]; Ref* ref; char pad0c[0xc]; int unk18; char pad1c[0x50]; Inner inner;
 void FUN_0097FA40(FUN_0097C210_Class&);
};
struct Slot { int unused; FUN_0097C210_Class* value; };
struct FUN_009DAC30_Context { Slot* items; int Find(int); };
struct GFxMovieRoot { void DoActions(); };
struct GFxSprite {
 virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual GFxMovieRoot* v16();
 char pad04[0xa0]; FUN_009DAC30_Context lookup;
 bool FUN_00966230(FUN_0097C210_Class*, FUN_0097C210_Class*);
};
void __fastcall FUN_00964E90(GFxSprite*);
// Replaces an entry after copying the old object's state.
// FUNCTION: 0x00966230
bool GFxSprite::FUN_00966230(FUN_0097C210_Class* oldObj, FUN_0097C210_Class* newObj) {
 int index = lookup.Find(oldObj->unk18);
 if (index == -1) return false;
 Slot* slot = &lookup.items[index];
 oldObj->v29();
 v16()->DoActions();
 newObj->FUN_0097FA40(*oldObj);
 if (newObj->inner.GetType() == 2 && oldObj->inner.GetType() == 2) {
  bool flag = (oldObj->inner.ToOuter()->flags >> 5) & 1;
  Outer* out = newObj->inner.ToOuter();
  int b = out->flags;
  b = flag ? (unsigned char)(b | 0x20) : (unsigned char)(b & 0xdf);
  newObj = (FUN_0097C210_Class* volatile&)newObj;
  out->flags = (unsigned char)b;
 }
 if (newObj) newObj->ref->AddRef(newObj);
 if (slot->value) slot->value->ref->Release(slot->value, 0);
 slot->value = newObj;
 FUN_00964E90(this);
 return true;
}


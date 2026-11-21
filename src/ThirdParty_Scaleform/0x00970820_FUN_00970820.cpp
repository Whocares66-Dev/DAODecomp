class RefObj { public: char pad[12]; int refs; void FUN_009802B0(); };
class RefCountedStringManager { public: char pad[0x78]; int unk78; int* FUN_0091FA10(int*, const char*); };
class GASValue { public: unsigned char type; unsigned char p1, p2, p3; int a, b, c; bool FUN_00982F20(RefCountedStringManager*); void FUN_00983360() throw(); };
class GASObjectInterface { public:
 virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12();
 virtual bool v13(int*, int*, GASValue*);
};
struct GASButtonObject { char pad[16]; GASObjectInterface obj; };
class GFxButtonCharacter { public:
 virtual void v0(); virtual void v1(); virtual void v2(); virtual bool v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual RefCountedStringManager* v22();
 char pad[0x6c]; GASButtonObject* unk70; char pad74[0x18]; unsigned short unk8C;
 bool FUN_00970820();
};
// Checks tabEnabled when the character's state requires it.
// FUNCTION: 0x00970820
bool GFxButtonCharacter::FUN_00970820() {
 if (!v3()) return false;
 
 if ((unk8C & 0x60) == 0) {
 GASButtonObject* obj = unk70;
 if (obj) {
  GASValue value; value.type = 0;
  RefCountedStringManager* mgr = v22();
  int* str;
  bool found = obj->obj.v13(&mgr->unk78, mgr->FUN_0091FA10((int*)&str, "tabEnabled"), &value);
  RefObj* ref = (RefObj*)str;
  if (--ref->refs == 0) ref->FUN_009802B0();
  if (found) { bool result = value.FUN_00982F20(mgr); if (value.type >= 5) value.FUN_00983360(); return result; }
  if (value.type >= 5) value.FUN_00983360();
 }
 return true;
 }
 return (unsigned short)(unk8C & 0x60) == 0x60;
}







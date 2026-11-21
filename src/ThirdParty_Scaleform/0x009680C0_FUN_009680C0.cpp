struct Entry { char pad[12]; int refs; void FUN_009802B0(); };
struct Table { Entry* FUN_00980310(const char*, int, unsigned); };
struct Value { unsigned char type; unsigned char p1, p2, p3; int d1, d2, d3; bool FUN_00982F20(void*); void FUN_00983360(); };
struct Interface;
struct Vtable { void* slots[13]; bool (__thiscall *get)(Interface*, unsigned**, Entry**, Value*); };
struct Interface { Vtable* vtable; };
struct Object { char pad[16]; Interface iface; };
struct GFxSprite {
 char pad0[0x70]; Object* object; char pad74[0x50]; int unkC4; char padC8[0x74]; unsigned* unk13C; char pad140[0x89]; unsigned char unk1C9;
 bool FUN_00967F80(); bool FUN_009680C0();
};
// Looks up focusEnabled and falls back to the inherited focus setting.
// FUNCTION: 0x009680C0
bool GFxSprite::FUN_009680C0() {
 if (!unk1C9) {
 Object* obj = object;
 if (obj) {
  Value value; value.type = 0; unsigned* context = unk13C;
  Entry* entry = ((Table*)((char*)context + 0x23c))->FUN_00980310("focusEnabled", 12, 0);
  ++entry->refs;
  bool found = obj->iface.vtable->get(&obj->iface, &unk13C, &entry, &value);
  Entry* e = entry; --e->refs; if (e->refs == 0) e->FUN_009802B0();
  if (found) { bool result = value.FUN_00982F20(&unkC4); if (value.type >= 5) value.FUN_00983360(); return result; }
  if (value.type >= 5) value.FUN_00983360();
 }
 return FUN_00967F80();
 }
 if (unk1C9 == 2) return FUN_00967F80();
 return unk1C9 == 1;
}




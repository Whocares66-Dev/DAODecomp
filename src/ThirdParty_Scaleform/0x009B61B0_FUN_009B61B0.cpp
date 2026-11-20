class Ref {
public:
 unsigned char type;
 double FUN_00983A20(int*);
 void FUN_00983360();
 void FUN_00983480(Ref*);
};
class GASObject {
public:
 bool FUN_0099AE60(int, GASObject*, Ref*);
 char pad[0x24];
 Ref** unk24;
 int unk28;
};
class GASArrayObject : public GASObject {
public:
 bool FUN_009B61B0(int, Ref*, Ref*);
};
// Reads an indexed array value or delegates to the base object.
// FUNCTION: 0x009B61B0
bool GASArrayObject::FUN_009B61B0(int context, Ref* key, Ref* out) {
 if (key->type == 3 || key->type == 4) {
  int index = (int)key->FUN_00983A20((int*)context);
  if (index >= 0) {
   if (index < unk28 && unk24[index]) out->FUN_00983480(unk24[index]);
   else { out->FUN_00983360(); out->type = 0; }
   return true;
  }
 }
 return GASObject::FUN_0099AE60(context, (GASObject*)key, out);
}

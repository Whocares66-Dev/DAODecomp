class Ctx; class StrNode;
namespace GMemory { void* __stdcall Alloc(unsigned); }
class GASValue {
public:
 unsigned char type; char pad[15];
 GASValue() : type(0) {} 
 void* operator new(unsigned n) { return GMemory::Alloc(n); }
 double FUN_00983A20(Ctx*);
 void FUN_00983480(GASValue*);
};
class GASObject {
public:
 char pad[0x24]; GASValue** unk24; int unk28;
 bool vfunction4(Ctx*, GASValue*, GASValue*, StrNode*); bool FUN_009B6D50(Ctx*, GASValue*, GASValue*, StrNode*);
};
class GASArrayObject {
public:
 char pad[0x10]; GASObject object;
 void FUN_009B67F0(int);
};
namespace GMemory { void* __stdcall Alloc(unsigned); }
// Assigns an indexed array value or delegates to the object implementation.
// FUNCTION: 0x009B6D50
bool GASObject::FUN_009B6D50(Ctx* ctx, GASValue* key, GASValue* value, StrNode* node) {
 if (key->type == 3 || key->type == 4) {
  int index = (int)key->FUN_00983A20(ctx);
  if (index >= 0) {
   if (index >= unk28) ((GASArrayObject*)((char*)this - 0x10))->FUN_009B67F0(index + 1);
   if (!unk24[index]) {
    unk24[index] = new GASValue;
   }
   unk24[index]->FUN_00983480(value);
   return true;
  }
 }
 return vfunction4(ctx,key,value,node);
}



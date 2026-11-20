struct GASValue;
struct State { void* unk0; void* unk4; unsigned char unk8; };
void __fastcall FUN_00980BF0(State*);
struct Interface;
struct InterfaceVtable { void* unk0; void* unk4; int (__thiscall *type)(Interface*); void* pad[11]; GASValue* (__thiscall *value)(Interface*, State*); };
struct Interface { InterfaceVtable* vtable; };
struct Object;
struct Dispatch { void (__thiscall *addref)(Object*); };
struct Object { int unk0; int unk4; Dispatch* unk8; int unkC; Interface iface; };
struct GASValue {
 unsigned char type; char pad[3]; Object* object; int unk8;
 void FUN_00983360();
 void FUN_00983ED0(const GASValue*);
 void FUN_00984200(Object*);
};
// Assigns an object or copies the value exposed by its interface.
// FUNCTION: 0x00984200
void GASValue::FUN_00984200(Object* object) {
 if (object && object->iface.vtable->type(&object->iface) == 0x17) {
  State state;
  FUN_00983ED0(object->iface.vtable->value(&object->iface, &state));
  FUN_00980BF0(&state);
  return;
 }
 if (type != 6 || this->object != object) {
  FUN_00983360();
  type = 6;
  this->object = object;
  if (object) object->unk8->addref(object);
 }
}

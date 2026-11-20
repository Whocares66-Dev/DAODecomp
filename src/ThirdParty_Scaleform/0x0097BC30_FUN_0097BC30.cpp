struct GFxASCharacter;
typedef void* (__thiscall *GetObject)(GFxASCharacter*);
typedef void (__thiscall *Acquire)(void*);
typedef void (__fastcall *Release)(void*, int);
typedef bool (__thiscall *Invoke)(void*, int, int, int);
struct ObjectVtable { GetObject slots[55]; };
struct RefVtable { Acquire acquire; Release release; };
struct InvokeVtable { Invoke slots[10]; };
struct Object { int pad[2]; RefVtable* refs; int padC; InvokeVtable* methods; };
struct GFxASCharacter {
 ObjectVtable* vtable;
 char pad[0x68];
 bool FUN_0097BC30(int a, int b, int c);
};
// Calls through the associated object's interface while holding a reference.
// FUNCTION: 0x0097BC30
bool GFxASCharacter::FUN_0097BC30(int a, int b, int c) {
 GFxASCharacter* base = (GFxASCharacter*)((char*)this - 0x6c);
 Object* object = (Object*)base->vtable->slots[54](base);
 if (object) {
 object->refs->acquire(object);
 bool result = object->methods->slots[9](&object->methods, a, b, c);
 object->refs->release(object, 0);
 return result;
 }
 return false;
}


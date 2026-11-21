#include <math.h>
#include <string.h>
namespace GMemory { void* __stdcall Alloc(unsigned); void __stdcall Free(void*); }
struct Holder;
void __fastcall FUN_0099E960(Holder*);
unsigned __stdcall FUN_0090F100(const unsigned char*, unsigned, unsigned);
struct Entry { unsigned next, hash, value; };
struct Table { unsigned count, mask; Entry entries[1]; };
struct HashTable { Table* table; void FUN_0099EB90(unsigned); void FUN_0099EE40(unsigned*, unsigned); };
struct VTable { void* pad[14]; const unsigned char* (__thiscall *get)(void*); };
struct Object { VTable* vtable; char pad[24]; unsigned flags; };
struct Context { char pad[12]; Object* object; };
struct Text { unsigned flags; char pad[8]; unsigned char text[1]; };
struct Value { char pad[8]; unsigned flags; Text* text; char pad10[4]; Context* context; };
// Resizes the table and reinserts its occupied entries.
// FUNCTION: 0x0099EB90
void HashTable::FUN_0099EB90(unsigned size) {
 if (size <= 0) { FUN_0099E960((Holder*)this); return; }
 unsigned capacity;
 if (size < 8) capacity = 8;
 else { float v = (float)log((float)(size - 1)); v = (float)(v / 0.6931471824645996); v = (float)(v + 1.0); capacity = 1 << (unsigned)v; }
 HashTable next = { 0 };
 next.table = (Table*)GMemory::Alloc(capacity * 12 + 8);
 next.table->count = 0;
 next.table->mask = capacity - 1;
 for (unsigned i = 0; i < capacity; ++i) next.table->entries[i].next = -2;
 if (table) {
  unsigned count = table->mask;
  for (unsigned index = 0; index <= count; ++index) {
   Entry* entry = &table->entries[index];
   if (entry->next != (unsigned)-2) {
    Value* value = (Value*)entry->value;
    const unsigned char* text;
    if (!(value->text->flags & 0x7fffffff)) text = value->context->object->vtable->get(value->context->object);
    else text = value->text->text;
    unsigned flags = (value->flags | value->context->object->flags) & 3;
    unsigned other = value->context->object->flags;
    unsigned hash = FUN_0090F100(text, strlen((const char*)text), 0x1505);
    next.FUN_0099EE40(&entry->value, hash ^ ((flags | other) & 3));
    entry->next = -2;
   }
  }
  GMemory::Free(table);
 }
 table = next.table;
}





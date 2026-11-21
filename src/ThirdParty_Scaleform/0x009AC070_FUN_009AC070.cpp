#include <windows.h>
#include <new>
struct GMemory { static void* __stdcall Alloc(unsigned); static void __stdcall Free(void*); };
struct Ref { unsigned* p; Ref(const Ref& r) : p(r.p) { InterlockedExchangeAdd((LONG*)(p+2),1); } };
struct Str { unsigned* p; void FUN_0090F280(); void FUN_0090F610(const char*, unsigned); };
struct Handle { int type; Ref data; unsigned hash; Handle(int, Ref); };
struct GFxTextFormat { char pad[0x58]; GFxTextFormat() throw(); };
void __fastcall FUN_009AB7B0(GFxTextFormat*);
struct Entry { Handle key; GFxTextFormat* value; int next; };
struct TableData { unsigned count, mask; int unk8; Entry entries[1]; };
struct Pair { Handle* first; GFxTextFormat** second; };
struct Table { TableData* data; int FUN_009AA900(const Handle&, unsigned); void FUN_009ABAC0(Pair*, unsigned); };
template<class T> struct GArrayDataBase { T* data; unsigned size; void Resize(unsigned); };
struct Input { int unk0; const char* text; unsigned length; };
template<class T> struct TextStyleParserHandler { void* vftable; Table* table; void FUN_009AC070(Input*, GArrayDataBase<GFxTextFormat*>*); };
// Finds or creates a formatting object for a selector and appends it to the array.
// FUNCTION: 0x009AC070
void TextStyleParserHandler<char>::FUN_009AC070(Input* input, GArrayDataBase<GFxTextFormat*>* out) {
 Str str; str.FUN_0090F280();
 int type = 0;
 if (input->length > 0 && input->text[0] == '.') {
  type = 1;
  str.FUN_0090F610(input->text + 1, input->length - 1);
 } else str.FUN_0090F610(input->text, input->length);
 Handle key(type, *(Ref*)&str);
 GFxTextFormat* value = 0;
 Table* t = table;
 if (t->data) {
  unsigned hash = t->data->mask & key.hash;
  int i = t->FUN_009AA900(key, hash);
  if (i >= 0) {
   Entry* e = &t->data->entries[i];
   if (e && &e->value) value = e->value;
  }
 }
 if (!value) {
  void* mem = GMemory::Alloc(0x58);
  value = mem ? new(mem) GFxTextFormat : 0;
  Pair pair = { &key, (GFxTextFormat**)&input };
  input = (Input*)value;
  table->FUN_009ABAC0(&pair, key.hash);
 } else FUN_009AB7B0(value);
 unsigned n = out->size + 1;
 out->Resize(n);
 out->data[n-1] = value;
 unsigned* q = key.data.p;
 if (InterlockedExchangeAdd((LONG*)(q + 2), -1) - 1 == 0) GMemory::Free(q);
 q = str.p;
 if (InterlockedExchangeAdd((LONG*)(q + 2), -1) - 1 == 0) GMemory::Free(q);
}





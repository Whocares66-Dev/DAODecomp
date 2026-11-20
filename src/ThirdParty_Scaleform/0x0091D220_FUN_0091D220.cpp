#include <intrin.h>
struct HashText { unsigned hash; int unk4, unk8; unsigned char text[1]; };
struct HashEntry { HashText* value; };
struct HashKey { HashEntry* entry; };
struct HashTable;
struct Result { HashTable* owner; unsigned index; __forceinline bool IsEnd() const; __forceinline unsigned char& GetValue() const; };
struct Pair { HashEntry* key; unsigned char* value; };
struct Slot { int unk0, unk4; unsigned char value; char pad[3]; };
struct HashData { unsigned unk0, mask; Slot slots[1]; };
struct HashTable {
 HashData* unk0;
 Result* FUN_00919010(Result*, HashKey*);
 void FUN_0091B4B0(Pair*, unsigned);
 void FUN_0091D220(HashEntry*, unsigned char*);
};
unsigned __stdcall FUN_0090F100(const unsigned char*, unsigned, unsigned);
__forceinline bool Result::IsEnd() const {
 if (!owner || !owner->unk0 || index > owner->unk0->mask) return true;
 return false;
}
__forceinline unsigned char& Result::GetValue() const {
 return owner->unk0->slots[index].value;
}
struct HashInput { unsigned length; const unsigned char* text; };
__forceinline unsigned Hash(HashInput input) { return FUN_0090F100(input.text, input.length, 0x1505); }
// Updates an existing value or inserts a key and value into the table.
// FUNCTION: 0x0091D220
void HashTable::FUN_0091D220(HashEntry* entry, unsigned char* value) {
 HashKey key = { entry };
 union { Result result; Pair pair; };
 FUN_00919010(&result, &key);
 if (!result.IsEnd()) {
  result.GetValue() = *value;
  return;
 }
 HashText* text = entry->value;
 HashInput input = { text->hash & 0x7fffffff, text->text };
 pair.key = entry;
 pair.value = value;
 unsigned hash = Hash(input);
 FUN_0091B4B0(&pair, hash);
}







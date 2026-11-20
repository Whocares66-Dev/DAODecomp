struct Entry { int value; int pad[6]; };
struct EntryArray { unsigned unk0; unsigned count; Entry entries[1]; };
struct EntryOwner { EntryArray* entries; };
struct Cursor {
 EntryOwner* owner; unsigned index;
 __forceinline bool valid() { return index <= owner->entries->count; }
 __forceinline void increment() { ++index; }
 __forceinline int value() { return owner->entries->entries[index].value; }
 void Advance();
};
// Advances past entries whose value is -2, bounded by the array count.
// FUNCTION: 0x009729C0
void Cursor::Advance() {
 if (valid()) {
  increment();
  while (valid() && value() == -2) increment();
 }
}

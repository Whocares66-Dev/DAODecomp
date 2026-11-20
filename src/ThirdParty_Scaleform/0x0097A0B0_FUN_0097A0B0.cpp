struct Value12 { unsigned a, b; void* c; };
struct FUN_00979F00_Class { void FUN_00979F00(const Value12&); char pad[0x50]; };
struct PageTable { unsigned count, capacity, unk8; void*** pages; void FUN_009F1100(unsigned); __forceinline void append(void* c) { unsigned index = count >> 6; if (index >= capacity) FUN_009F1100(index); pages[index][count & 63] = c; ++count; } };
struct FUN_0097A0B0_Class {
 unsigned width, height; char pad[0xc]; FUN_00979F00_Class list; PageTable table;
 void FUN_0097A0B0(unsigned, unsigned, void*);
};
// Inserts a value into the bounded collection or the overflow page table.
// FUNCTION: 0x0097A0B0
void FUN_0097A0B0_Class::FUN_0097A0B0(unsigned a, unsigned b, void* c) {
 if (a && b && a <= width && b <= height) {
  Value12 value = {a,b,c};
  list.FUN_00979F00(value);
 } else {
  table.append(c);
 }
}

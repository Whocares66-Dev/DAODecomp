struct Entry { int unk0; unsigned unk4; char pad8[20]; unsigned unk1C; };
struct Array { Entry** data; };
__forceinline int compare(Entry* entry, unsigned* key) {
 unsigned value = *key;
 unsigned start = entry->unk1C;
 if (value >= start && value < start + entry->unk4) return 0;
 return start - value;
}
// Searches sorted ranges for the address in the key.
// FUNCTION: 0x00985200
int FUN_00985200(Array* array, int count, unsigned* key) {
 int low = 0;
 int high = count - 1;
 if (high > 0) {
  do {
   if (high == -1) break;
   int mid = (high + low) / 2;
   int cmp = compare(array->data[mid], key);
   if (cmp == 0) return mid;
   if (cmp < 0) low = mid + 1;
   else high = mid - 1;
  } while (low < high);
 }
 if (low == high && compare(array->data[low], key) == 0) return low;
 return -1;
}

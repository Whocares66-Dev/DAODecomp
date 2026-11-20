struct Entry { unsigned flags; int unk4; int start; int unkC[5]; int length; };
struct Array { Entry** entries; int count; };
__forceinline int Compare(Entry* e, int value) {
 unsigned char flag = (e->flags >> 31) & 1;
 int start = e->start;
 if (flag && (start &= 0xffffff) == 0xffffff) start = -1;
 if (value >= start) {
  int length = flag ? *((unsigned char*)&e->start + 3) : e->length;
  if (value < start + length) return 0;
 }
 return start - value;
}
// Searches the entry ranges for the supplied position.
// FUNCTION: 0x009AF3F0
int FUN_009AF3F0(Array* a, int* key) {
 int first = 0;
 int count = a->count;
 if (count > 0) {
  int value = *key;
  Entry** entries = a->entries;
  do {
   int half = count >> 1;
   int mid = first + half;
   if (Compare(entries[mid], value) < 0) {
    first = mid + 1;
    count -= half + 1;
   } else count = half;
  } while (count > 0);
 }
 return first;
}

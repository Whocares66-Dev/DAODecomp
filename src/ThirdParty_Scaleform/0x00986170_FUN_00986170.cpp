struct UnknownRange {
 int start, length, unk8;
 int FUN_0091FB10(int) const;
};

// Finds the insertion position for a value among ranges.
// FUNCTION: 0x00986170
unsigned __fastcall FUN_00986170(void* self, void*, int value) {
 if (!((unsigned*)self)[1]) return 0;
 unsigned lo = 0, hi = ((unsigned*)self)[1] - 1, previous = 0;
 while (lo < hi) {
  if (hi == (unsigned)-1) break;
  unsigned mid = (lo + hi) >> 1;
  UnknownRange* r = &(*(UnknownRange**)self)[mid];
  int cmp;
  if (value >= r->start && value <= r->start + r->length - 1) return mid;
  if (value < r->start) cmp = r->start - value;
  else cmp = r->length - value + r->start;
  if (cmp == 0) return mid;
  if (cmp < 0) { previous = lo; lo = mid + 1; }
  else hi = mid - 1;
 }
 if (lo == hi && (*(UnknownRange**)self)[lo].FUN_0091FB10(value) == 0) return lo;
 while (previous < hi) {
  UnknownRange* r = &(*(UnknownRange**)self)[previous + 1];
  int cmp;
  if (value >= r->start && value <= r->start + r->length - 1) return previous;
  if (value < r->start) cmp = r->start - value;
  else cmp = r->length - value + r->start;
  if (cmp >= 0) break;
  ++previous;
 }
 return previous;
}



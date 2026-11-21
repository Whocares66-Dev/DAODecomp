struct GFxTextAllocator { void FUN_0098D690(unsigned, unsigned); };
struct FUN_009989B0_Data { char pad0[16]; GFxTextAllocator* allocator; };
struct FUN_009989B0 { char pad0[16]; FUN_009989B0_Data* data; void* holder; char pad18[0x4c]; unsigned char flags; void run(unsigned, unsigned, bool); void FUN_00998A90(unsigned, unsigned, bool); };
// Updates a text range and its backing allocator.
// FUNCTION: 0x00998A90
void FUN_009989B0::FUN_00998A90(unsigned first, unsigned last, bool format) {
 if (holder) {
  if (last < first) { unsigned t = last; last = first; first = t; }
  run(first, last, format);
  if (!(flags & 1)) {
   FUN_009989B0_Data* d = data;
   if (last >= first) last -= first; else last = 0;
   d->allocator->FUN_0098D690(first, last);
  }
 }
}



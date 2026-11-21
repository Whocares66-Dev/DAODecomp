struct FUN_0090F140 { void* ptr; unsigned size; void* unk8; void* unkC; void Clear(); };
struct GFxTextFormat { int unk0; int unk4; void (**unk8)(); };
struct GFxTextAllocator { void FUN_00989900(FUN_0090F140*, unsigned, unsigned); GFxTextFormat* FUN_0098D5D0(int, int); };
struct Holder { void FUN_00920010(void*, unsigned); void FUN_00920070(void*, unsigned, void*); };
struct FUN_009989B0_Data { char pad[16]; GFxTextAllocator* allocator; char pad14[0x139]; unsigned char flags; };
extern wchar_t DAT_00ADEF14;
struct FUN_009989B0 { char pad[16]; FUN_009989B0_Data* data; Holder* holder; void run(unsigned, unsigned, bool); };
// Extracts a range of text and optionally its format for the holder.
// FUNCTION: 0x009989B0
void FUN_009989B0::run(unsigned first, unsigned last, bool format) {
 if (holder && !(data->flags & 0x10)) {
  if (last < first) { unsigned t = last; last = first; first = t; }
  FUN_0090F140 text = {0, 0, 0, 0};
  data->allocator->FUN_00989900(&text, first, last);
  if (format) {
   GFxTextFormat* f = data->allocator->FUN_0098D5D0(first, last);
   holder->FUN_00920070(text.ptr ? text.ptr : &DAT_00ADEF14, text.size, f);
   if (f) ((void (__fastcall*)(GFxTextFormat*, int))f->unk8[1])(f, 0);
  } else {
   holder->FUN_00920010(text.ptr ? text.ptr : &DAT_00ADEF14, text.size);
  }
  text.Clear();
 }
}

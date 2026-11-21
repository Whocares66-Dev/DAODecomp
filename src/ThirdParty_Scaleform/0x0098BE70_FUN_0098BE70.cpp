struct GFxTextFormatData { char pad[4]; int FUN_0090EEA0(); };
struct GFxTextFormat { char pad[0x14]; GFxTextFormatData data; char pad2[0x12]; unsigned short flags; };
struct ScaleformUnknown { unsigned short* data; unsigned count; unsigned short* FUN_00984FC0(unsigned); unsigned FUN_00985120(); bool FUN_009850D0(); void FUN_0098B960(void*, GFxTextFormat*, unsigned, unsigned); };
void __stdcall FUN_0098B960(void*, GFxTextFormat*, unsigned, unsigned);
struct Array { ScaleformUnknown** entries; int count; };
__forceinline bool RangeFinished(int* result, int index, Array*& array) {
 array = (Array*)((volatile int*)result)[0];
 if (!array) return true;
 if (index < 0) return true;
 if (index >= array->count) return true;
 return false;
}
struct FUN_00987A30_Object {
 char pad[0x10]; void* unk10; char pad14[0x14]; unsigned char unk28;
 int* Get(int*, int, int*);
 void FUN_0098BE70(GFxTextFormat*, unsigned, unsigned);
};
__declspec(noinline) unsigned short* ScaleformUnknown::FUN_00984FC0(unsigned index) {
 if (data != 0 && index < count) return data + index;
 return 0;
}
__declspec(noinline) bool ScaleformUnknown::FUN_009850D0() {
 if (count > 0 && *FUN_00984FC0(count - 1) == 0) return true;
 return false;
}
__declspec(noinline) unsigned ScaleformUnknown::FUN_00985120() {
 unsigned value = count;
 if (value > 0 && FUN_009850D0()) --value;
 return value;
}
// Applies a text format over a range of entries.
// FUNCTION: 0x0098BE70
void FUN_00987A30_Object::FUN_0098BE70(GFxTextFormat* format, volatile unsigned start, unsigned end) {
 int result[2]; unsigned initial = start;
 Get(result, initial, (int*)&start);
 unsigned pos = start;
 unsigned remaining = end - initial;
 int index = result[1];
 Array* array;
 while (!RangeFinished(result, index, array)) {
  ScaleformUnknown* item = array->entries[index];
  unsigned length = item->FUN_00985120();
  unsigned last = remaining + pos;
  if (last > length) last = length;
  if (last == length && item->FUN_009850D0()) { ++last; if (remaining != -1) ++remaining; }
  item->FUN_0098B960(unk10, format, pos, last);
  remaining += pos - last;
  pos = 0;
  if (index < ((Array*)result[0])->count) ++index;
 }
 if ((format->flags & 0x100) && format->data.FUN_0090EEA0()) unk28 |= 1;
}




class ScaleformStringRef {
public:
 int** unk0;
 int GetLengthCached();
 void FUN_009806C0(int**, int, int);
};
// Returns a substring or the shared empty string.
// FUNCTION: 0x009B4790
int** FUN_009B4790(int** out, ScaleformStringRef* str, int start, int count)
{
 if (count == 0) {
  *out = (int*)((char*)str->unk0[1] + 0x14);
  ++(*out)[3];
  return out;
 }
 if (start < 0) start = 0;
 int length = str->GetLengthCached();
 if (start >= length) {
  *out = (int*)((char*)str->unk0[1] + 0x14);
  ++(*out)[3];
  return out;
 }
 if (count < 0 || start + count > length) count = length - start;
 str->FUN_009806C0(out, start, start + count);
 return out;
}

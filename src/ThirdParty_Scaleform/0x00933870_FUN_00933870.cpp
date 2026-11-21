#include <string.h>
struct RefObj { char* text; int unk4, unk8, refs; void FUN_009802B0(); __forceinline void Release() { if (--refs == 0) FUN_009802B0(); } };
struct FUN_009804B0Receiver { RefObj* FUN_009804B0(const char*); RefObj* FUN_009803E0(const char*, int); };
struct Context { int pad[4]; struct { RefObj* empty; int pad4[0x228/4]; FUN_009804B0Receiver receiver; __forceinline RefObj* Create(const char* p, unsigned n) { return receiver.FUN_009804B0(p + n + 1); } __forceinline RefObj* Create(const char* p, int n) { return receiver.FUN_009803E0(p,n); } } unk10; };
__forceinline bool FindSplit(RefObj** input, int& pos) {
 const char* text = (*input)->text;
 pos = -1;
 const char* p = strchr(text, ':');
 if (!p) p = strrchr(text, '.');
 if (!p) { if (!strrchr(text, '/')) return false; }
 else pos = p - text;
 return true;
}
// Splits a path into its prefix and suffix using a colon or period.
// FUNCTION: 0x00933870
bool FUN_00933870(Context** context, RefObj** input, RefObj** prefix, RefObj** suffix) {
 int pos;
 if (!FindSplit(input, pos)) return false;
 RefObj* v;
 if (pos >= 0) {
  v = (*context)->unk10.Create((*input)->text, (unsigned)pos);
  v->refs += 2;
  (*suffix)->Release();
  *suffix = v;
  if (--v->refs == 0) v->FUN_009802B0();
 } else {
  v = (*context)->unk10.empty;
  ++v->refs;
  (*suffix)->Release();
  *suffix = v;
 }
 if (pos > 0 && (*input)->text[pos-1] == '/') --pos;
 if (pos >= 0) {
  v = (*context)->unk10.Create((*input)->text, pos);
  v->refs += 2;
  (*prefix)->Release();
  *prefix = v;
  if (--v->refs == 0) v->FUN_009802B0();
 } else {
  v = *input;
  ++v->refs;
  (*prefix)->Release();
  *prefix = v;
 }
 return true;
}

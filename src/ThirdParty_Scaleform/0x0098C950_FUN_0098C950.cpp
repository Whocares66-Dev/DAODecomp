#include <string.h>
#include "GFxStyledText.h"  // verified class header (tools/adopt.py)
unsigned __cdecl FUN_0091F8A0(const wchar_t*);
struct FormatOwner {
 wchar_t* data; unsigned count; int pad8[5]; unsigned unk1C;
 unsigned FUN_00985120(); int FUN_009850D0(); wchar_t* FUN_00984FC0(unsigned); void FUN_0098AF50();
 wchar_t* FUN_009898C0(void*, unsigned, unsigned);
 void FUN_0098B960(void*, GFxTextFormat*, unsigned, unsigned);
 void FUN_0098BD20(void*, GFxTextFormat*);
};
class StyledTextAppender : public GFxStyledText {
public:
 FormatOwner* FUN_00986B60() const;
 FormatOwner* FUN_0098C3D0(GFxTextParagraphFormat*);
 unsigned FUN_0098C950(const wchar_t*, unsigned, int, GFxTextFormat*, GFxTextParagraphFormat*);
};
wchar_t* FormatOwner::FUN_00984FC0(unsigned index) {
 return data && index < count ? data + index : 0;
}
int FormatOwner::FUN_009850D0() {
 if (count > 0 && *FUN_00984FC0(count - 1) == 0) return 1;
 return 0;
}
unsigned FormatOwner::FUN_00985120() {
 unsigned value = count;
 if (value > 0 && FUN_009850D0()) --value;
 return value;
}
// Appends text split into paragraphs.
// FUNCTION: 0x0098C950
unsigned StyledTextAppender::FUN_0098C950(const wchar_t* text, unsigned length, int mode, GFxTextFormat* format, GFxTextParagraphFormat* paragraphFormat) {

 unsigned ch = 0;
 if (length == (unsigned)-1) length = FUN_0091F8A0(text);
 const wchar_t* end = text + length;
 FormatOwner* paragraph = FUN_00986B60();
 unsigned pos; if (!paragraph) pos = 0; else pos = paragraph->unk1C;
 const wchar_t* initial = text; unsigned initialPos = pos; ((void (__thiscall *)(GFxStyledText*, unsigned, unsigned, const wchar_t*))(*(void***)this)[2])(this, initialPos, length, initial);
 unsigned total = 0; unsigned index = 0;
 do {
  unsigned previous;
  if (!(index++ > 0) && paragraph) { paragraph->FUN_0098AF50(); previous = paragraph->FUN_00985120(); }
  else { paragraph = FUN_0098C3D0(paragraphFormat); previous = 0; paragraph->unk1C = pos; }
  unsigned n = 0;
  if (!mode && ch == 13 && *text == 10) { ++text; --length; if (!length) break; }
  while (n < length) { ch = text[n]; if (ch == 10 || ch == 13 || ch == 0) break; ++n; }
  if (ch == 10 || ch == 13) ++n;
  wchar_t* dest = paragraph->FUN_009898C0(unk10, previous, n);
  memcpy(dest, text, n * 2);
  text += n; length -= n;
  if (ch == 10 || ch == 13) {
   bool flag = ((unsigned char)unk28 >> 1) & 1;
   if (ch != (flag ? 13 : 10)) {
    unsigned size = paragraph->FUN_00985120();
    if (size > 0) paragraph->data[size-1] = (unsigned char)(flag ? 13 : 10);
    ch = (unk28 & 2) ? 13 : 10;
   }
  }
  paragraph->FUN_0098B960(unk10, format, previous, (unsigned)-1);
  pos += previous + n; total += n;
 } while (text < end && ch);
 if (ch == ((unk28 & 2) ? 13 : 10)) paragraph = FUN_0098C3D0(paragraphFormat);
 paragraph->FUN_0098BD20(unk10, format);
 return total;
}






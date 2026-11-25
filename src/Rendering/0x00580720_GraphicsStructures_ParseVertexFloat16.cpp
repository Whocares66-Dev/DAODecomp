#include <ctype.h>
#include "WideStringStream.h"

// out of line in the exe (0x004D29A0)
template<> std::wistream& std::wistream::get(wchar_t& ch);

namespace Math { void __cdecl FloatsToHalfFloats(unsigned short*, const float*, unsigned int); }
namespace GraphicsStructures {
// FUNCTION: 0x00580720
int __cdecl ParseVertexFloat16(const wchar_t* text, void* out, int count) {
 int n;
 WideStringStream ss;
 ss.stream.clear();
 ss.stream << text;
 int i = count;
 n = 0;
 for (;;) {
  while (!ss.AtEnd()) {
   if (isdigit(ss.FUN_004D29C0()) || (wchar_t)ss.FUN_004D29C0() == L'.' || (wchar_t)ss.FUN_004D29C0() == L'-') break;
   wchar_t ch; ss.stream.get(ch);
  }
  if (ss.AtEnd() == 1) return n * i * 2;
  int bytes;
  if (i > 0) {
   unsigned short* p = (unsigned short*)out;
   do { float v; ss.stream >> v; Math::FloatsToHalfFloats(p, &v, 1); ++p; } while (--i);
  i = (volatile int&)count;
  bytes = i * 2;
  } else { bytes = i * 2; }
  ++n; out = (char*)out + bytes;
 }
}
}

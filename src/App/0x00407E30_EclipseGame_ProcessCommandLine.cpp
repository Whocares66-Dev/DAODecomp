#include <windows.h>
#include <wctype.h>
#include <xstring>
#include <xlocale>
namespace std { template<> const ctype<wchar_t>& use_facet<ctype<wchar_t> >(const locale&); }
#include <string>
#include <sstream>
#include <memory>
#include <vector>
// Expose the two additional standard string overloads used by this caller.
#define find find(wchar_t, unsigned) const; unsigned find
#define replace operator=(const basic_string&); basic_string& replace
#include "ECBase/ECString.h"
#undef replace
#undef find
extern wchar_t DAT_00ADEE0C[];
class EclipseGame { public: void ProcessCommandLineOption(ECBase::ECString*, std::wstring*, bool); void ProcessCommandLine(ECBase::ECString*, bool); };
__forceinline wchar_t CommandLineCharAt(const ECBase::ECString* s, unsigned p) {
 if (p <= s->GetLength()) return s->textref()[p];
 return 0;
}
#pragma strict_gs_check(on)
// FUNCTION: 0x00407E30
void EclipseGame::ProcessCommandLine(ECBase::ECString* commandLine, bool applyDirs) {
 unsigned end = commandLine->_Mysize;
 unsigned p = 0;
 do {
  p = commandLine->find(L'-', p);
  if (p == 0xffffffff) return;
  {
   ECBase::ECString key;
   ECBase::ECString value;
   ++p;
   while (p != end) {
    if (!iswalnum(CommandLineCharAt(commandLine, p))) {
     if (p != end && CommandLineCharAt(commandLine, p) == L'=') {
      ++p;
      while (p != end && !(CommandLineCharAt(commandLine, p) == L'-')) {
       value.append(1, CommandLineCharAt(commandLine, p));
       ++p;
      }
      __pragma(inline_depth(0))
      static_cast<std::wstring&>(value) = value.Trim(DAT_00ADEE0C);
      __pragma(inline_depth(255))
     }
     break;
    }
    key.append(1, CommandLineCharAt(commandLine, p));
    ++p;
   }
   ProcessCommandLineOption(&key, &value, applyDirs);
  }
 } while (p != 0xffffffff && p != end);
}

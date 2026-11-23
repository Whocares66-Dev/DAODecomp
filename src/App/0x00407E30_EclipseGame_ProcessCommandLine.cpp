#include <windows.h>
#include <wctype.h>
#include <xstring>
#include <xlocale>
#include <string>
#include <sstream>
#include <memory>
#include <vector>
#include "ECBase/ECString.h"
extern wchar_t DAT_00ADEE0C[];
class EclipseGame { public: void ProcessCommandLineOption(ECBase::ECString*, ECBase::ECString*, bool); void ProcessCommandLine(ECBase::ECString*, bool); };
__forceinline wchar_t CommandLineCharAt(const ECBase::ECString* s, unsigned p) {
 if (p <= s->GetLength()) return s->textref()[p];
 return 0;
}
#pragma strict_gs_check(on)
// FUNCTION: 0x00407E30
void EclipseGame::ProcessCommandLine(ECBase::ECString* commandLine, bool applyDirs) {
 unsigned end = commandLine->size();
 unsigned p = 0;
 do {
  __pragma(inline_depth(0))
  p = commandLine->find(L'-', p);
  __pragma(inline_depth(255))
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
      static_cast<ECBase::ECString::BaseString&>(value) = value.Trim(DAT_00ADEE0C);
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

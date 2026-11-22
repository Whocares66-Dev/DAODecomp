// best attempt, score 8 (0 = match), GPT-6.1 Terra (Codex): score 8, zero differing bytes; references at +0x42 and +0x56 fail name checks. NAME: 0x004C5530 std::list<std::pair<std::wstring,?>>::_Buyheadnode cannot be right because the VC8 list sort calls _Buynode there; 0x004067D0 has the same library name but is the list constructor used by the array constructor. Both DirectoryEntry and pair instantiations produce identical bytes and the same name failures.
// VC8 also declares a wstring typedef while including <list>.
#define wstring VC8_wstring
#include <list>
#undef wstring
#include "ECFileAccess/DirectoryEntry.h"

// FUNCTION: 0x004C9550 std::list<ECFileAccess::DirectoryEntry>::sort
template void std::list<ECFileAccess::DirectoryEntry>::sort();

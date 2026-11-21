// best attempt, score 4 (0 = match), matched before an upstream rename: only names need updating
#include "StringHandlePair.h"  // verified class header (tools/adopt.py)
namespace std {

}





// FUNCTION: 0x004F71D0
StringHandlePair::StringHandlePair(const std::wstring& name, const void* handle)
    : text(name), res(*(const Resources*)handle)
{
}

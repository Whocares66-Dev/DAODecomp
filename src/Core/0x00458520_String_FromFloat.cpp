#include "ECBase/ECString.h"
#include <sstream>

// FUNCTION: 0x00458520
void __cdecl FromFloat(float* value, void* textOut)
{
    std::wstringstream ss;
    ss << *value;
    ((ECBase::ECString*)textOut)->Assign(ss.str().c_str());
}

#include <sstream>
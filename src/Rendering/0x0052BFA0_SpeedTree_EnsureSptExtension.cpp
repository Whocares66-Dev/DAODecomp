#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)

namespace std {
template<> basic_string<unsigned short>::~basic_string();
template<> basic_string<unsigned short>& basic_string<unsigned short>::append(const unsigned short*);
}

typedef std::basic_string<unsigned short> GameString;

struct String {
    GameString ToLowerAscii();
};

// FUNCTION: 0x0052BFA0
namespace SpeedTree {
void __stdcall EnsureSptExtension(void* wstr)
{
    GameString lower = ((String*)wstr)->ToLowerAscii();
    if (((ECBase::ECString*)&lower)->Find(L".spt", 0) == -1) {
        ((GameString*)wstr)->append(reinterpret_cast<const unsigned short*>(L".spt"));
    }
}
}

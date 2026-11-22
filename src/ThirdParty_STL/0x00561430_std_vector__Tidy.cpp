// Keep VC8's unused string alias separate from Resources.h's declaration.
#define wstring VC8WString
#include <vector>
#undef wstring
#include "Resources.h"  // verified class header (tools/adopt.py)


struct Elem36 {
    int unk0;
    int unk4;
    Resources res;
    int unk20;
    int unk24;
    int unk28;
    int unk2C;
    int unk30;
    int unk34;

};

// FUNCTION: 0x00561430 std::vector<Elem36>::_Tidy
template class std::vector<Elem36>;
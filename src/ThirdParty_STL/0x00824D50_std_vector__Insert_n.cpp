#ifndef WIN32
#define WIN32
#endif
#include <Nxp.h>
#include <vector>
#include "Elem16.h"

// FUNCTION: 0x00824D50 std::vector<NxGroupsMask>::_Insert_n
template void std::vector<NxGroupsMask>::_Insert_n(std::vector<NxGroupsMask>::iterator, std::vector<NxGroupsMask>::size_type, const NxGroupsMask&);

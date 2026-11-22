#include <vector>
#include <windows.h>

// Isolate the header's legacy standard-library stand-ins from the real STL
// used for this explicit instantiation.
namespace CTlkStd { using namespace std; }
#define std CTlkStd
#include "CTlkTable.h"
#undef std

// Resources.h and CTlkTable.h expose incompatible auxiliary declarations.
namespace ResourceDeclarations {
#include "Resources.h"
}

inline bool operator==(const CTlkTable::TlkEntry& a, const CTlkTable::TlkEntry& b) { return a.file == b.file; }
inline bool operator<(const CTlkTable::TlkEntry& a, const CTlkTable::TlkEntry& b) { return a.file < b.file; }

// FUNCTION: 0x004E52E0 std::vector<CTlkTable::TlkEntry>::resize
template class std::vector<CTlkTable::TlkEntry>;

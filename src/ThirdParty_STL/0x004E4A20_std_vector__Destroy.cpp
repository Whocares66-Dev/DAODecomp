// Keep the STL typedef separate from the verified header's legacy string class.
#define wstring STLWideString
#include <vector>
#undef wstring
#include "Resources.h"  // verified class header (tools/adopt.py)

inline Resources::~Resources() { Release(); }
class TlkFile {};
namespace CTlkTable {
struct TlkEntry {
    TlkFile* file;
    Resources resource;
    int unk8;
    ~TlkEntry() {}
};
}
// FUNCTION: 0x004E4A20 std::vector<CTlkTable::TlkEntry>::_Destroy
template class std::vector<CTlkTable::TlkEntry>;

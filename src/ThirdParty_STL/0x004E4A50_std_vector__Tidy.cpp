#include <vector>
#include <memory>
#include <utility>
// The resource header's legacy string declaration is unused by this instantiation.
#define wstring ResourcesWideString
#include "Resources.h"
#undef wstring

inline Resources::~Resources() { Release(); }

struct TlkEntry {
    int unk0;
    Resources res;
    int unk8;
    ~TlkEntry() {}
};

// FUNCTION: 0x004E4A50 std::vector<TlkEntry>::_Tidy
template class std::vector<TlkEntry>;

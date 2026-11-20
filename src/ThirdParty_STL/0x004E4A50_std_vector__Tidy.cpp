#include <vector>
#include <memory>
#include <utility>

struct Resources {
    void Release();
};

struct TlkEntry {
    int unk0;
    Resources res;
    int unk8;
    ~TlkEntry() { res.Release(); }
};

// FUNCTION: 0x004E4A50 std::vector<TlkEntry>::_Tidy
template class std::vector<TlkEntry>;

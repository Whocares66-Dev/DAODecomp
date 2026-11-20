#include <vector>
class Resources { public: int unk0; void Release(); };
class TlkFile {};
namespace CTlkTable {
struct TlkEntry {
    TlkFile* file;
    Resources resource;
    int unk8;
    ~TlkEntry() { resource.Release(); }
};
}
// FUNCTION: 0x004E4A20 std::vector<CTlkTable::TlkEntry>::_Destroy
template class std::vector<CTlkTable::TlkEntry>;

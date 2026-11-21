#define _SECURE_SCL 1
#include <vector>
#pragma inline_depth(255)
#pragma inline_recursion(on)
namespace Multithreading {
template<class T> class SynchSafePointer {
public:
    int unk0, unk4;
    ~SynchSafePointer() { Release(); }
    void Release();
    SynchSafePointer& operator=(const SynchSafePointer&);
};
}
namespace GUI { namespace HeadPreset {
struct ModelWeight {
    Multithreading::SynchSafePointer<int> ptr;
    int weight;
    ModelWeight& operator=(const ModelWeight& o) { ptr = o.ptr; weight = o.weight; return *this; }
    bool operator==(const ModelWeight& o) const { return weight == o.weight; }
    bool operator<(const ModelWeight& o) const { return weight < o.weight; }
};
} }
// FUNCTION: 0x007BD9B0 std::vector<GUI::HeadPreset::ModelWeight>::operator=
template class std::vector<GUI::HeadPreset::ModelWeight>;





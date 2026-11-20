// Candidate for 0x00739070 std::vector<GUICharGen::SliderEntry>::_Tidy.
#include <vector>
#include <memory>
#include <utility>

// stand-in for std::wstring: the game's wstring destructor is an out-of-line call (0x004C0DB0)
struct WStringStandIn {
    int pad[7];
    ~WStringStandIn();
};

namespace GUICharGen {
struct SliderEntry {
    int unk0;
    int unk4;
    int unk8;
    WStringStandIn name;
    int unk_28[10];
};
}

// FUNCTION: 0x00739070 std::vector<GUICharGen::SliderEntry>::_Tidy
template class std::vector<GUICharGen::SliderEntry>;

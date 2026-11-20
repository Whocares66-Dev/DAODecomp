#include <vector>
namespace GUI { class GUIPaperdoll { public: struct SliderEntry { int data[20]; SliderEntry(); SliderEntry(const SliderEntry&); ~SliderEntry(); }; }; }
// FUNCTION: 0x00800A80 std::vector<GUI::GUIPaperdoll::SliderEntry>::push_back
template class std::vector<GUI::GUIPaperdoll::SliderEntry>;

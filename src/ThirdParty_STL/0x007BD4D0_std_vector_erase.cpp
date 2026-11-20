#define _SECURE_SCL 1
#pragma inline_depth(255)
#pragma inline_recursion(on)
#include <vector>
#pragma inline_depth(255)
#pragma inline_recursion(on)
namespace Multithreading { template<class T> class SynchSafePointer { public: void* target; unsigned char weak; void Release(); ~SynchSafePointer() { Release(); } }; }
namespace GUI { namespace HeadPreset {
struct ModelWeight { Multithreading::SynchSafePointer<int> ptr; int value; ModelWeight& operator=(const ModelWeight& o) { ptr.target=o.ptr.target; ptr.weak=o.ptr.weak; value=o.value; if (value == 5) value += 3; return *this; } bool operator==(const ModelWeight& o) const { return value == o.value; } bool operator<(const ModelWeight& o) const { return value < o.value; } };
} }
namespace std { template<> GUI::HeadPreset::ModelWeight* copy<GUI::HeadPreset::ModelWeight*, GUI::HeadPreset::ModelWeight*>(GUI::HeadPreset::ModelWeight*, GUI::HeadPreset::ModelWeight*, GUI::HeadPreset::ModelWeight*); }
// FUNCTION: 0x007BD4D0 std::vector<GUI::HeadPreset::ModelWeight>::erase
template std::vector<GUI::HeadPreset::ModelWeight>::iterator std::vector<GUI::HeadPreset::ModelWeight>::erase(std::vector<GUI::HeadPreset::ModelWeight>::iterator, std::vector<GUI::HeadPreset::ModelWeight>::iterator);







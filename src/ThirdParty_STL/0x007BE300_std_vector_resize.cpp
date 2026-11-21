#define _SECURE_SCL 1
#include <vector>
namespace Multithreading { template<class T> class SynchSafePointer { public: void* target; unsigned char weak; void Release(); ~SynchSafePointer() { Release(); } }; }
namespace GUI { namespace HeadPreset { struct ModelWeight { Multithreading::SynchSafePointer<int> ptr; int value; }; } }
// FUNCTION: 0x007BE300 std::vector<GUI::HeadPreset::ModelWeight>::resize
template void std::vector<GUI::HeadPreset::ModelWeight>::resize(unsigned int, GUI::HeadPreset::ModelWeight);

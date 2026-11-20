#include <algorithm>
class Resources { public: int unk0; Resources& operator=(const Resources&); };
namespace Multithreading { template<class T> struct SynchSafePointer; template<> struct SynchSafePointer<Resources> : Resources {}; }
// FUNCTION: 0x00573710 std::_Fill<Multithreading::SynchSafePointer<Resources>*>
template void std::_Fill(Multithreading::SynchSafePointer<Resources>*, Multithreading::SynchSafePointer<Resources>*, const Multithreading::SynchSafePointer<Resources>&);

#include <algorithm>
#include <string>
namespace ECBase { class ECString : public std::wstring {}; }
namespace SmartData { template<class T> class Attribute { public: int pad[3]; T value; __declspec(noinline) T& Get() { return value; } }; }
class CodexEntry { public: char pad[0x58]; SmartData::Attribute<ECBase::ECString> resRef; };
struct CodexEntryNameLess { bool operator()(CodexEntry* a, CodexEntry* b) const { return a->resRef.Get() < b->resRef.Get(); } };
// FUNCTION: 0x006EE640 std::_Insertion_sort<CodexEntry**,CodexEntryNameLess>
template void std::_Insertion_sort(CodexEntry**, CodexEntry**, CodexEntryNameLess);

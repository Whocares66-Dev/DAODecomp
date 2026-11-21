#include <vector>
#include <map>
#include <string>
struct Nested { std::map<int,int> values; int unk0C; int unk10; Nested() : unk10(0) {} };
namespace Graphics { struct MaterialStateEntry { int unk[5]; Nested nested; std::string text; }; }
namespace ECBase { template<class T> class ECDynArray : public std::vector<T> { public: void Clear(bool release); }; }
// FUNCTION: 0x004FB5A0
void ECBase::ECDynArray<Graphics::MaterialStateEntry>::Clear(bool release) {
 if (release) { this->clear(); std::vector<Graphics::MaterialStateEntry>().swap(*this); }
 else if (!this->empty()) { this->resize(0); }
}

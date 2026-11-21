#include <vector>
#include <string>
#include <utility>
namespace std {
template<> struct pair<wstring, wstring> {
    wstring first, second;
    pair();
    pair(const pair&);
    pair& operator=(const pair&);
    ~pair();
};
}
namespace GUI { namespace HeadPreset {
struct MaterialVector {
    std::pair<std::wstring, std::wstring> names;
    int data[5];
};
}}
// FUNCTION: 0x007B6AA0 std::vector<GUI::HeadPreset::MaterialVector>::resize
template class std::vector<GUI::HeadPreset::MaterialVector>;

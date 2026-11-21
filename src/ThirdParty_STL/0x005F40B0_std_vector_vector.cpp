#include <vector>
#include <string>
namespace std {
template<> __declspec(noinline) basic_string<wchar_t>::basic_string();
}
class AddInsManager {
public:
    struct AddInEntry {
        std::wstring name;
        int unk1C, unk20, unk24;
        bool unk28, unk29, unk2A, unk2B;
        AddInEntry() {
            unk1C = 0;
            unk28 = true;
            unk20 = 0;
            unk24 = 0;
            unk29 = false;
            unk2A = false;
            unk2B = false;
        }
    };
};
namespace std {
template<> void vector<AddInsManager::AddInEntry>::resize(unsigned int, AddInsManager::AddInEntry);
}
namespace ECBase {
// LoadAddIns uses the ECDynArray out-of-range default element for this local.
template<class T> class ECDynArray : public std::vector<T> {
public:
    ECDynArray(unsigned int n);
};
// FUNCTION: 0x005F40B0
template<> ECDynArray<AddInsManager::AddInEntry>::ECDynArray(unsigned int n)
{
    if (n > 0)
        resize(n, AddInsManager::AddInEntry());
}
}

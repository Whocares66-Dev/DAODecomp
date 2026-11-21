#include <vector>
#include <string>
namespace std { template<> basic_string<wchar_t>::~basic_string(); }
namespace Online {
class WStringPair {
public:
    WStringPair();

    int unk0[2];
    std::wstring unk8;
    std::wstring unk24;
};
}
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    void Clear(bool release);
};
}
// FUNCTION: 0x00500C20
void ECBase::ECDynArray<Online::WStringPair>::Clear(bool release)
{
    if (release) {
        erase(begin(), end());
        std::vector<Online::WStringPair>().swap(*this);
    } else {
        if (!empty()) resize(0);
    }
}





#include <vector>
#include <string>

class Offer {
public:
    Offer();
    ~Offer();
    std::wstring unk00;
    std::wstring unk1C;
    std::wstring unk38;
    int unk54;
    std::wstring unk58;
    std::wstring unk74;
    std::wstring unk90;
    std::wstring unkAC;
    std::wstring unkC8;
    std::wstring unkE4;
    std::wstring unk100;
    std::wstring unk11C;
    std::wstring unk138;
    std::wstring unk154;
    int unk170;
};

namespace ECBase {
template<class T> class ECDynArray {
public:
    void Clear(bool release);
};
}

// FUNCTION: 0x0049DA50
void ECBase::ECDynArray<Offer>::Clear(bool release)
{
    std::vector<Offer>& v = *(std::vector<Offer>*)this;
    if (release) {
        v.erase(v.begin(), v.end());
        std::vector<Offer> tmp;
        tmp.swap(v);
    } else {
        if (!v.empty()) {
            v.resize(0);
        }
    }
}

#include <vector>
#include <string>
namespace std { template<> basic_string<wchar_t>::~basic_string(); }
namespace Online {
class HttpRecord {
public:
    HttpRecord();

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
// FUNCTION: 0x00485340
void ECBase::ECDynArray<Online::HttpRecord>::Clear(bool release)
{
    if (release) {
        erase(begin(), end());
        std::vector<Online::HttpRecord>().swap(*this);
    } else {
        if (!empty()) resize(0);
    }
}





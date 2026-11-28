#include "ECBase/ECString.h" // verified class header (tools/adopt.py)
#include <vector>
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

namespace std
{
template <> vector<int>::size_type vector<int>::size() const;
template <> basic_string<char> &basic_string<char>::operator=(const basic_string<char> &);
} // namespace std

// The verified vector specialization exposes its four-word storage as pad.
struct HistoryView
{
    int unk0;
    std::wstring *first;
    std::wstring *last;
    std::wstring *capacityEnd;

    unsigned int size() const;
    __forceinline bool empty() const
    {
        return (first == 0 ? 0 : last - first) == 0;
    }
};

class Core
{
  public:
    template <class T> T *VectorAtOrEmpty(unsigned int index);
};

namespace Console
{
class Console
{
  public:
    int pad0[0xBC / 4];
    std::vector<std::wstring> history;
    int padCC[(0xEC - 0xCC) / 4];
    unsigned char unkEC, unkED, unkEE, unkEF;
    int unkF0, unkF4;
    ECBase::ECString unkF8;

    void NavigateHistory(bool previous);
};
} // namespace Console

// FUNCTION: 0x00841B20
void Console::Console::NavigateHistory(bool previous)
{
    if (reinterpret_cast<const HistoryView *>(&history)->empty() || unkEE == 1 || unkEC == 0)
    {
        _ReadWriteBarrier();
        return;
    }

    if (previous == true)
    {
        --unkF4;
        if (unkF4 < 0)
            unkF4 = 0;
    }
    else
    {
        ++unkF4;
        int index = unkF4;
        if (index >= static_cast<int>(reinterpret_cast<const std::vector<int> *>(&history)->size()))
        {
            unkF4 = reinterpret_cast<const std::vector<int> *>(&history)->size();
            unkF8.Assign(L"");
            _ReadWriteBarrier();
            return;
        }
    }

    std::wstring *entry = reinterpret_cast<Core *>(&history)->VectorAtOrEmpty<std::wstring>(unkF4);
    reinterpret_cast<std::string &>(unkF8.textref()) = reinterpret_cast<const std::string &>(*entry);
}

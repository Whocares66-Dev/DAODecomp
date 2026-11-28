#include <string>
template <> std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t> &);
template <> std::basic_string<wchar_t>::~basic_string();
// Candidate for 0x004DFA60 ECResMan::NameList::NameList.

namespace std
{

template <class A, class B> class list
{
  public:
    list()
    {
        buf4 = _Buynode();
        unk8 = 0;
    }
    static void *_Buynode();
    void clear();
    ~list()
    {
        clear();
        ::operator delete(buf4);
        buf4 = 0;
    }
    int unk0;
    void *buf4;
    int unk8;
};
} // namespace std

namespace ECResMan
{
class NameList
{
  public:
    NameList(std::wstring n);
    std::list<unsigned int, std::wstring> items;
    std::wstring name;
    ~NameList();
};
} // namespace ECResMan

// FUNCTION: 0x004DFA60
ECResMan::NameList::NameList(std::wstring n) : items(), name(n)
{
}

#include <windows.h>
#include "ECBase/ECString.h"

namespace std
{
template <class T> class list
{
  public:
    char unk0[8];
    int size;
    char unk1[28];
    T pop_front();
    void clear();
    ~list();
};
} // namespace std

struct IniPopped
{
    ECBase::ECString key;
    std::list<std::wstring> items;
};

class IniFile
{
  public:
    ECBase::ECString base;
    std::list<IniPopped> unk1C;
    void Clear();
};

// FUNCTION: 0x004E2900
void IniFile::Clear()
{
    while (unk1C.size != 0)
    {
        IniPopped p = unk1C.pop_front();
        p.items.clear();
    }
    unk1C.clear();
    base.Assign(L"");
}

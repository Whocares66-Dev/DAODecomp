#include <windows.h>

namespace std
{
template <class K, class V> struct map
{
    map(const map &other);
    ~map();
    int pad[3];
};
struct wstring
{
    int pad[7];
    wstring(const wstring &other);
    ~wstring();
};
} // namespace std

namespace CCModule
{
class AreaListEntry : public std::map<int, std::wstring>
{
  public:
    AreaListEntry(const AreaListEntry &other);
    std::wstring name;
    int unk28;
};

// FUNCTION: 0x00602DC0
AreaListEntry::AreaListEntry(const AreaListEntry &other) : std::map<int, std::wstring>(other), name(other.name)
{
    unk28 = other.unk28;
}
} // namespace CCModule

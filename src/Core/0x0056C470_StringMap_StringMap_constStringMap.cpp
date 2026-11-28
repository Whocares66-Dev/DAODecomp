namespace std
{
struct wstring
{
    int pad[7];
    wstring();
    ~wstring();
};
template <class A, class B> struct pair
{
    A first;
    B second;
};
} // namespace std

namespace Core
{
template <class T> class IndexedList
{
  public:
    IndexedList(const IndexedList &source);
    ~IndexedList();
};
} // namespace Core

struct StringMap : Core::IndexedList<std::pair<unsigned int, std::wstring> >
{
    int pad0[10];
    std::wstring name;
    StringMap(const StringMap &other);
    ~StringMap();
};

// FUNCTION: 0x0056C470
StringMap::StringMap(const StringMap &other) : Core::IndexedList<std::pair<unsigned int, std::wstring> >(other)
{
}

namespace std
{
struct wstring
{
    int pad[7];
    wstring();
    ~wstring();
};
struct less
{
};
template <class T> struct allocator
{
    allocator() throw()
    {
    }
};
} // namespace std

struct PlotEntry
{
    int a0, a1, a2, a3, a4, a5;
};

namespace stdext
{
template <class K, class Pr> struct hash_compare
{
    Pr comp;
    hash_compare() : comp()
    {
    }
};

template <class K, class V, class Tr = hash_compare<K, std::less>, class Al = std::allocator<V> > struct hash_map
{
    int pad[0x28 / 4];
    __declspec(noinline) hash_map(const Tr &a, const Al &b)
    {
        pad[8] = 1;
        pad[9] = 1;
    }
    ~hash_map();
};
} // namespace stdext

class PlotManager
{
  public:
    stdext::hash_map<std::wstring, PlotEntry> plots;
    std::wstring defaultKey;
    PlotEntry defaultEntry;
    PlotManager(PlotEntry args);
};

// FUNCTION: 0x0075DA30
PlotManager::PlotManager(PlotEntry args)
    : plots(stdext::hash_compare<std::wstring, std::less>(), std::allocator<PlotEntry>()), defaultKey()
{
    defaultEntry = args;
}

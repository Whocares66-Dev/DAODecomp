namespace std
{
struct wstring
{
    int pad[7];
};
} // namespace std

class PlotManager;
namespace stdext
{
template <class K, class V> struct hash_map
{
    int pad[0x28 / 4];
    ~hash_map();
};
} // namespace stdext

namespace ECBase
{
template <class T> class ECDynArray
{
  public:
    int pad0[4];
    ~ECDynArray();
};
} // namespace ECBase

class PlotManager
{
  public:
    stdext::hash_map<std::wstring, int> plots;
    int pad28[(0x5C - 0x28) / 4];
    ECBase::ECDynArray<unsigned int> resources;
    void Clear();
    ~PlotManager();
};

// FUNCTION: 0x0075E9F0
PlotManager::~PlotManager()
{
    this->Clear();
}

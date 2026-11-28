struct AmbientDialogEntry;

namespace stdext
{
struct HashEmpty
{
    HashEmpty()
    {
    }
};
struct HashAlloc
{
    HashAlloc()
    {
    }
};

template <class K, class V> struct _Hash
{
    __declspec(noinline) _Hash(const HashEmpty &comp = HashEmpty(), const HashAlloc &alloc = HashAlloc())
    {
        Initialize();
    }
    void Initialize();
    ~_Hash();
    int pad0[10];
};
} // namespace stdext

namespace std
{
template <class T> struct vector
{
    vector(unsigned int count);
    ~vector();
    int pad[4];
};
} // namespace std

namespace ECBase
{
template <class K, class V> struct ECHashMap : stdext::_Hash<K, V>
{
    ECHashMap() : stdext::_Hash<K, V>()
    {
        defaultKey = 0;
        defaultValue = 0;
    }
    ~ECHashMap();
    unsigned int defaultKey;
    V defaultValue;
};
} // namespace ECBase

class CAmbientDialogManager
{
  public:
    CAmbientDialogManager();
    bool gateWasShut;
    ECBase::ECHashMap<unsigned int, AmbientDialogEntry *> entries;
    std::vector<void *> savedBarks;
};

// FUNCTION: 0x006FEF20
CAmbientDialogManager::CAmbientDialogManager() : gateWasShut(false), savedBarks(0)
{
}

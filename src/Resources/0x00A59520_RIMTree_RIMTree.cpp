namespace std
{
struct wstring
{
    wstring();
    wstring(const wchar_t *s);
    ~wstring();
    char pad[0x1C];
};
template <class K, class V> struct map
{
    void DeleteAllValues();
    int pad[11];
};
template <class T> struct vector
{
    vector(unsigned int count);
    ~vector();
    int pad[4];
};
} // namespace std

class RIMTree;

template <class V> struct WStringMap
{
    WStringMap(V defaultValue);
    ~WStringMap();
    std::map<std::wstring, RIMTree *> map;
};

class RIMTree
{
  public:
    ~RIMTree();
    bool UpdateUnload();
    std::wstring name;                  // +0x00
    WStringMap<void *> children;        // +0x1C
    std::vector<std::wstring> rimNames; // +0x48
    RIMTree *parent;                    // +0x58
    void *manager;                      // +0x5C
    std::wstring addinFolder;           // +0x60
};

// FUNCTION: 0x00A59520
RIMTree::~RIMTree()
{
    UpdateUnload();
    children.map.DeleteAllValues();
}

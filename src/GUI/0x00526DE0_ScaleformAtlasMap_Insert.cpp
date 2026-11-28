namespace std
{
struct wstring
{
    int pad[7];
    wstring(const wstring &other);
    ~wstring();
};
} // namespace std

struct Range5
{
    int v[5];
};

struct KeyRec
{
    std::wstring first;
    Range5 second;
    KeyRec(const std::wstring &f, const Range5 &s) : first(f), second(s)
    {
    }
};

struct Tmp12
{
    int a;
    int b;
    int c;
};

struct Node
{
    int pad[2];
    bool found;
};

class ScaleformAtlasMap
{
  public:
    bool Insert(const std::wstring &name, const Range5 &record);

  private:
    Node *FUN_00526830(Tmp12 *out, const KeyRec *key);
};

// FUNCTION: 0x00526DE0
bool ScaleformAtlasMap::Insert(const std::wstring &name, const Range5 &record)
{
    KeyRec kr(name, record);
    Tmp12 out;
    Node *node = FUN_00526830(&out, &kr);
    return node->found;
}

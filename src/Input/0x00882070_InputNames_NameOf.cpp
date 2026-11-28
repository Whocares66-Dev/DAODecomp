namespace std
{
struct wstring
{
    int pad[7];
    wstring(const wchar_t *s);
    wstring(const wstring &other);
    ~wstring();
};
template <class K, class V> struct map
{
    void *head;
    int size;
    void *find(void *out, void *key);
    void *operator[](void *key);
    ~map();
};
template <class T> struct _Tree
{
    ~_Tree();
};
} // namespace std

struct Elem;

class InputNames : public std::_Tree<Elem>
{
  public:
    int pad0[11];
    std::map<std::wstring, void *> names;

  public:
    void *NameOf(void *out, unsigned int *word);
};

void __cdecl _invalid_parameter_noinfo();

struct FindOut
{
    int first;
    int second;
};

// FUNCTION: 0x00882070
void *InputNames::NameOf(void *out, unsigned int *word)
{
    std::map<unsigned int, std::wstring> *words = (std::map<unsigned int, std::wstring> *)this;
    FindOut local;
    *(volatile int *)&local.first = 0;
    int size = *(volatile int *)&words->size;
    int *p = (int *)words->find(&local, word);
    if (p[0] == 0 || p[0] != (int)this)
    {
        _invalid_parameter_noinfo();
    }
    if (p[1] == size)
    {
        ((std::wstring *)out)->std::wstring::wstring(L"---<ERROR - Unregistered value >---");
        return out;
    }
    void *source = words->operator[](word);
    ((std::wstring *)out)->std::wstring::wstring(*(std::wstring *)source);
    return out;
}

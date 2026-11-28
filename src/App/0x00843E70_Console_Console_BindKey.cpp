namespace std
{
template <class K, class V> struct map
{
    void *operator[](const K *key);
};
struct wstring
{
    int unk0;
    void operator=(void *other);
};
} // namespace std

namespace Console
{
class Console
{
  public:
    int pad0[0x80 / 4];
    std::map<unsigned short, std::wstring> unk80;
    bool BindKey(unsigned short key, void *command);
};
} // namespace Console

// FUNCTION: 0x00843E70
bool Console::Console::BindKey(unsigned short key, void *command)
{
    if (((int *)command)[5] == 0)
    {
        return false;
    }
    int *node = (int *)unk80[&key];
    if (node[5] != 0)
    {
        return false;
    }
    ((std::wstring *)unk80[&key])->operator=(command);
    return true;
}

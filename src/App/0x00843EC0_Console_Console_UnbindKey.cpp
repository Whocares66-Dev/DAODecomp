#include "ECBase/ECString.h" // verified class header (tools/adopt.py)
namespace std
{
template <class K, class V> struct map
{
    void *operator[](const K *key);
};
} // namespace std

extern int DAT_00ADEF14;

namespace Console
{
class Console
{
  public:
    int pad0[0x80 / 4];
    std::map<unsigned short, std::wstring> unk80;
    bool UnbindKey(unsigned short key);
};
} // namespace Console

// FUNCTION: 0x00843EC0
bool Console::Console::UnbindKey(unsigned short key)
{
    int *node = (int *)unk80[&key];
    if (node[5] == 0)
    {
        return false;
    }
    ((ECBase::ECString *)unk80[&key])->Assign((const wchar_t *)&DAT_00ADEF14);
    return true;
}

#include <map>
#include <string>
#include <utility>

typedef std::map<std::wstring, std::wstring> WMap;

struct FindResult {
    WMap::iterator it;
    bool found;
};

struct WMapEx : WMap {
    FindResult* find_pair(FindResult* out, const std::wstring& key);
};

// FUNCTION: 0x0067FC80
FindResult* WMapEx::find_pair(FindResult* out, const std::wstring& key)
{
    *(int*)&out->it = 0;
    ((int*)&out->it)[1] = 0;
    out->found = false;
    WMap::iterator i = find(key);
    if (i != end()) {
        out->found = true;
        out->it = i;
    }
    return out;
}

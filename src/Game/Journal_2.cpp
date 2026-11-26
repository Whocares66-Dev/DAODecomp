#include "ECBase/ECString.h"
#include <map>
#include <string>
#include <utility>

class Journal {
public:
    int pad0[0x1cc / 4];
    ECBase::ECString storyPlot;
    void SetStoryPlot(ECBase::ECString w0);
};

typedef std::map<std::wstring, std::wstring> WMap;

struct FindResult {
    WMap::iterator it;
    bool found;
};

struct WMapEx : WMap {
    FindResult* find_pair(FindResult* out, const std::wstring& key);
};

// From src/Game/0x0064DBA0_Journal_SetStoryPlot.cpp
// FUNCTION: 0x0064DBA0
void Journal::SetStoryPlot(ECBase::ECString w0) {
    storyPlot.operator=(w0);
}

// From src/Game/0x006F0680_Journal_MapTryFind.cpp
// FUNCTION: 0x006F0680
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

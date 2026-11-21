// best attempt, score 17 (0 = match), GPT-6.1 Terra (Codex): Score 17, 221 bytes; differing registers and scheduling at +0x51-0x74, +0x86, +0x9c. Volatile result fields and delaying second load reduced score from 137 to 17; external MapTryFind declaration preserves score. Tested declaration order, explicit map local, parameter and vector reference types, branch inversion, helper, and alternate field types; register allocation remained swapped. Suspect compiler register allocation differences.
namespace ECBase { struct ECString {}; template<class T> struct ECDynArray {}; }
namespace std {
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
template<class T> struct vector {
    int pad[4];
    vector(unsigned int count);
    void push_back(void* value);
    ~vector();
};
}

struct TryFindResult {
    int* volatile first;
    volatile int second;
    bool found;
};

class PlotDestinationMap {
public:
    char pad0[0x38];
    bool Insert(void* tag, void* plots);
};

class Journal {
public:
    char pad0[0x118];
    PlotDestinationMap plotDestinationMap;
    template<class K, class V> void MapTryFind(TryFindResult* outResult, void* key);
    void RebuildPlotDestinations();
    void AddPlotDestination(void* tag, void* plotGuid, bool refresh);
};

void __cdecl _invalid_parameter_noinfo();

// FUNCTION: 0x006F6130
void Journal::AddPlotDestination(void* tag, void* plotGuid, bool refresh)
{
    unsigned count = ((unsigned*)tag)[5];
    if (count > 0) {
        TryFindResult r;
        ((Journal*)&this->plotDestinationMap)->MapTryFind<ECBase::ECString, ECBase::ECDynArray<ECBase::ECString> >(&r, tag);
        if (r.found) {
            int* node = r.first;
            int pos = node ? r.second : (_invalid_parameter_noinfo(), r.second);
            std::vector<std::wstring>* list = pos != node[1]
                ? (std::vector<std::wstring>*)(pos + 0x28)
                : (_invalid_parameter_noinfo(), (std::vector<std::wstring>*)(pos + 0x28));
            list->push_back(plotGuid);
        } else {
            std::vector<std::wstring> v(0);
            v.push_back(plotGuid);
            this->plotDestinationMap.Insert(tag, &v);
        }
        if (refresh)
            this->RebuildPlotDestinations();
    }
}





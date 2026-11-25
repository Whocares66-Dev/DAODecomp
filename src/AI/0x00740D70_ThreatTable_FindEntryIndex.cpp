#include <vector>
struct ThreatEntry {
    int id;
    float a;
    float b;
};

extern "C" void __cdecl _invalid_parameter_noinfo();


class ThreatTable {
public:
    std::vector<ThreatEntry> entries;
    static ThreatEntry s_outOfRangeEntry;
    int FindEntryIndex(unsigned int objectId);
    __forceinline ThreatEntry* GetEntry(unsigned int index)
    {
        if (index < entries.size())
            return &entries[index];
        return &s_outOfRangeEntry;
    }
};

// FUNCTION: 0x00740D70
int ThreatTable::FindEntryIndex(unsigned int objectId)
{
    unsigned int result = 0xffffffff;
    unsigned int n = entries.size();
    for (unsigned int i = 0; i < n; ++i) {
        if (GetEntry(i)->id == objectId)
            result = i;
    }
    return result;
}

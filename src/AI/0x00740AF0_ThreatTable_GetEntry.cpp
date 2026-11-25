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
    ThreatEntry* GetEntry(unsigned int index);
};

// FUNCTION: 0x00740AF0
ThreatEntry* ThreatTable::GetEntry(unsigned int index)
{
    if (index < entries.size())
        return &entries[index];
    return &s_outOfRangeEntry;
}

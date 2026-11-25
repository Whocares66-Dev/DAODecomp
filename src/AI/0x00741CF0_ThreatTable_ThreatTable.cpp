#include <vector>
struct ThreatEntry {
    int id;
    float a;
    float b;
    ThreatEntry() : id(-1), a(0.0f), b(0.0f) {}
};



class ThreatTable {
public:
    std::vector<ThreatEntry> entries;
    ThreatTable(unsigned int count);
    ~ThreatTable();
};

// FUNCTION: 0x00741CF0
ThreatTable::ThreatTable(unsigned int count)
{
    if (count > 0)
        entries.resize(count, ThreatEntry());
}

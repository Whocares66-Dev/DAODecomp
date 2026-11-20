#include <vector>

struct ThreatEntry {
    int id;
    float a;
    float b;
};

class ThreatTable {
public:
    std::vector<ThreatEntry> entries;
    void RemoveAt(unsigned int index);
};

// FUNCTION: 0x00741840
void ThreatTable::RemoveAt(unsigned int index)
{
    if (index < entries.size()) {
        entries.erase(entries.begin() + index, entries.begin() + index + 1);
    }
}

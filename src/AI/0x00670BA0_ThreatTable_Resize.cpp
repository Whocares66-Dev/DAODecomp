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
    void Resize(int n);
    ~ThreatTable();
};

// FUNCTION: 0x00670BA0
void ThreatTable::Resize(int n) {
    entries.resize(n, ThreatEntry());
}

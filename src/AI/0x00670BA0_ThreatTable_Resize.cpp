struct ThreatEntry {
    int id;
    float a;
    float b;
    ThreatEntry() : id(-1), a(0.0f), b(0.0f) {}
};

namespace std {
template <class T>
struct vector {
    void resize(unsigned int n, T v);
    void _Tidy() throw();
    ~vector() throw();
};
}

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

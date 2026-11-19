struct ThreatEntry {
    int id;
    float a;
    float b;
    ThreatEntry() : id(-1), a(0.0f), b(0.0f) {}
};

namespace std {
template <class T>
struct vector {
    int _Alval;
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
    vector() : _Myfirst(0), _Mylast(0), _Myend(0) {}
    void resize(unsigned int n, T v);
    void _Tidy() throw();
    ~vector() throw();
};
}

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

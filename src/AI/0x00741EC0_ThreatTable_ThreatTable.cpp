namespace std {
template <class T>
struct vector {
    void _Tidy() throw();
    ~vector() throw();
};
}

class ThreatTable {
public:
    std::vector<void*> entries;
    void Resize(int n);
    ~ThreatTable();
};

// FUNCTION: 0x00741EC0
ThreatTable::~ThreatTable() {
    Resize(0);
}

struct ThreatEntry {
    int id;
    float a;
    float b;
};

struct EntryLess {
    bool operator()(const ThreatEntry& l, const ThreatEntry& r) const;
};

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std {
template <class T>
struct vector {
    int _Alval;
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
};

void _Sort(ThreatEntry* first, ThreatEntry* last, int ideal, int pred);
}

class ThreatTable {
public:
    std::vector<ThreatEntry> entries;
    void Sort(const EntryLess& comparer);
};

// FUNCTION: 0x00741A60
void ThreatTable::Sort(const EntryLess& comparer)
{
    union { unsigned char c; int i; } flag;
    ThreatEntry* last = entries._Mylast;
    if (entries._Myfirst > last) {
        _invalid_parameter_noinfo();
    }
    ThreatEntry* first = entries._Myfirst;
    if (first > entries._Mylast) {
        _invalid_parameter_noinfo();
    }
    flag.c = *(const unsigned char*)&comparer;
    std::_Sort(first, last, (int)(last - first), flag.i);
}

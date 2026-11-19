struct ThreatEntry {
    int id;
    float a;
    float b;
};

extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template <class T>
struct vector {
    int _Alval;
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
    unsigned int size() const { return _Myfirst == 0 ? 0 : _Mylast - _Myfirst; }
    T& operator[](unsigned int pos) {
        if (!(pos < size())) _invalid_parameter_noinfo();
        return *(_Myfirst + pos);
    }
};
}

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

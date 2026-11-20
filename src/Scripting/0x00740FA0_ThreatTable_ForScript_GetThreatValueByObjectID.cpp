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
    int FindEntryIndex(unsigned int objectId);
    __forceinline ThreatEntry* GetEntry(unsigned int index)
    {
        if (index < entries.size())
            return &entries[index];
        return &s_outOfRangeEntry;
    }
    float ForScript_GetThreatValueByObjectID(unsigned int objectId);
};

// FUNCTION: 0x00740FA0
float ThreatTable::ForScript_GetThreatValueByObjectID(unsigned int objectId)
{
    float result = 0.0f;
    unsigned int idx = FindEntryIndex(objectId);
    if (idx != 0xffffffff) {
        ThreatEntry* e = GetEntry(idx);
        result = e->b + e->a;
    }
    return result;
}

struct PartyPickerEntry { int pad[13]; };   // 52 bytes (the stride in the original's divide by 0x34)

struct PartyPickerEntryLess {
    bool operator()(const PartyPickerEntry& l, const PartyPickerEntry& r) const;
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

void _Sort(PartyPickerEntry* first, PartyPickerEntry* last, int ideal, int pred);
}

class PartyPickerEntryVector {
public:
    std::vector<PartyPickerEntry> entries;
    void Sort(const PartyPickerEntryLess& comparer);
};

// FUNCTION: 0x0076ABD0
void PartyPickerEntryVector::Sort(const PartyPickerEntryLess& comparer)
{
    union { unsigned char c; int i; } flag;
    PartyPickerEntry* last = entries._Mylast;
    if (entries._Myfirst > last) {
        _invalid_parameter_noinfo();
    }
    PartyPickerEntry* first = entries._Myfirst;
    if (first > entries._Mylast) {
        _invalid_parameter_noinfo();
    }
    flag.c = *(const unsigned char*)&comparer;
    std::_Sort(first, last, (int)(last - first), flag.i);
}

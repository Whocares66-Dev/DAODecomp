void __cdecl _invalid_parameter_noinfo();
class KeyedEntryList {
public:
    struct Entry { int key, unk4, unk8; };
    int unk0;
    Entry* first;
    Entry* last;
    void GetFirstAndLast(void* outFirst, void* outLast);
};
struct CheckedEntryIterator {
    const KeyedEntryList* _Mycont;
    KeyedEntryList::Entry* _Myptr;
    __forceinline CheckedEntryIterator(KeyedEntryList::Entry* p, const KeyedEntryList* c) {
        if (!(c != 0 && c->first <= p && p <= c->last)) _invalid_parameter_noinfo();
        _Mycont = c; _Myptr = p;
    }
    __forceinline CheckedEntryIterator operator-(int off) const {
        CheckedEntryIterator tmp = *this;
        if (!(tmp._Mycont != 0)) _invalid_parameter_noinfo();
        if (!(tmp._Myptr - off <= tmp._Mycont->last && tmp._Myptr - off >= tmp._Mycont->first)) _invalid_parameter_noinfo();
        tmp._Myptr -= off;
        return tmp;
    }
    __forceinline KeyedEntryList::Entry& operator*() const {
        if (!(_Mycont != 0)) _invalid_parameter_noinfo();
        if (!(_Myptr < _Mycont->last)) _invalid_parameter_noinfo();
        return *_Myptr;
    }
};
// FUNCTION: 0x007065D0
void KeyedEntryList::GetFirstAndLast(void* outFirst, void* outLast) {
    if (first != 0) {
        int diff = (int)last - (int)first;
        if (diff / 0xc != 0) {
            CheckedEntryIterator b(first, this);
            *(void**)outFirst = &*b;
            CheckedEntryIterator e(last, this);
            *(void**)outLast = &*(e - 1) + 1;
            return;
        }
    }
    *(void**)outFirst = 0;
    *(void**)outLast = 0;
}

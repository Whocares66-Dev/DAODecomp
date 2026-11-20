// Candidate for 0x005F1F10 AddInsManager::EraseVectorElementAt<?>, shaped like ECDynArray::RemoveAt (0x007D55F0).

void __cdecl _invalid_parameter_noinfo();

class AddInRecord {
public:
    char pad[0x2c];
};

namespace std {
template<class T> class vector {
public:
    void erase(void* out, void* self, T* first, void* self2, T* last);
};
}

class AddInsManager {
public:
    int pad0;
    AddInRecord* first;
    AddInRecord* last;
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    __forceinline void CheckIter(AddInRecord* p) {
        if (p > last || p < first) _invalid_parameter_noinfo();
    }
    void EraseVectorElementAt(unsigned int index);
};

// FUNCTION: 0x005F1F10
void AddInsManager::EraseVectorElementAt(unsigned int index)
{
    void* loc[4];
    AddInRecord* begin = first;
    if (begin != 0 && index < size()) {
        if (begin > last) _invalid_parameter_noinfo();
        loc[1] = begin;
        AddInRecord* p = begin + index;
        CheckIter(p);
        loc[0] = this;
        loc[1] = p;
        AddInRecord* e = p + 1;
        CheckIter(e);
        begin = first;
        if (begin > last) _invalid_parameter_noinfo();
        loc[3] = begin;
        AddInRecord* r = begin + index;
        CheckIter(r);
        ((std::vector<AddInRecord>*)this)->erase(&loc[2], this, r, loc[0], e);
    }
}

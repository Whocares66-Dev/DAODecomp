// Candidate for 0x005F1F10 AddInsManager::EraseVectorElementAt<?>, shaped like ECDynArray::RemoveAt (0x007D55F0).

#include "Legacy/AddInRecordStandIns.h"  // verified class header (tools/adopt.py)
void __cdecl _invalid_parameter_noinfo();

// The erased elements have a 0x2c-byte stride.
typedef unsigned char Element[0x2c];

namespace std {
template<> class vector<Element> : public ECBase::ECDynArray<Element> {
public:
    int pad[4];
    void erase(void* out, void* self, Element* first, void* self2, Element* last);
};
}

class AddInsManager {
public:
    int pad0;
    Element* first;
    Element* last;
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    __forceinline void CheckIter(Element* p) {
        if (p > last || p < first) _invalid_parameter_noinfo();
    }
    void EraseVectorElementAt(unsigned int index);
};

// FUNCTION: 0x005F1F10
void AddInsManager::EraseVectorElementAt(unsigned int index)
{
    void* loc[4];
    Element* begin = first;
    if (begin != 0 && index < size()) {
        if (begin > last) _invalid_parameter_noinfo();
        loc[1] = begin;
        Element* p = begin + index;
        CheckIter(p);
        loc[0] = this;
        loc[1] = p;
        Element* e = p + 1;
        CheckIter(e);
        begin = first;
        if (begin > last) _invalid_parameter_noinfo();
        loc[3] = begin;
        Element* r = begin + index;
        CheckIter(r);
        reinterpret_cast<std::vector<Element>*>(this)->erase(&loc[2], this, r, loc[0], e);
    }
}

void __cdecl _invalid_parameter_noinfo();

#include "C2DASource.h"

namespace std {
template<class T> struct list {
    struct Node {
        Node* next;
        Node* prev;
        T value;
    };
    int unk0;
    Node* _Myhead;
    unsigned _Mysize;
};

template<class T> struct _List_iterator {
    const list<T>* _Mycont;
    typename list<T>::Node* _Ptr;
};

template<class A, class B> struct pair {
    pair();
    A first;
    B second;
};
}

namespace ECBase {
class ECString {
public:
    int unk0;
    int data4[4];
    unsigned unk14;
    unsigned capacity18;
    bool PrefixEqualsNoCase(ECString* other, unsigned n);
};

template<class T> class ECList {
public:
    typedef std::pair<std::_List_iterator<T>, bool> Position;

    std::list<T> entries;
    T defaultValue;

    __forceinline T& GetCurrent(const Position& pos) {
        if (pos.second) {
            const volatile std::_List_iterator<T>& iter = pos.first;
            const std::list<T>* container = iter._Mycont;
            if (!container)
                _invalid_parameter_noinfo();
            typename std::list<T>::Node* node = iter._Ptr;
            if (node == container->_Myhead)
                _invalid_parameter_noinfo();
            return node->value;
        }
        return defaultValue;
    }

    T& ListFrontOrDefault(Position& pos);
    T& GetNext_0xC(Position& pos);
};
}

class M2DA : public C2DASource {
public:
    virtual ~M2DA();
    bool AddPartFromResource(ECBase::ECString* resource, bool reserveRows);
    int AddMatchingParts(ECBase::ECList<ECBase::ECString>* resourceList, bool reserveRows);

    ECBase::ECString unk4;
};

// FUNCTION: 0x004ECC90
int M2DA::AddMatchingParts(ECBase::ECList<ECBase::ECString>* resourceList, bool reserveRows)
{
    int count = 0;
    unsigned prefixLength;
    if (resourceList != 0 && (prefixLength = unk4.unk14) != 0) {
        ECBase::ECList<ECBase::ECString>::Position pos;
        resourceList->ListFrontOrDefault(pos);
        while (pos.second) {
            ECBase::ECString* resource = &resourceList->GetCurrent(pos);
            if (resource->PrefixEqualsNoCase(&unk4, static_cast<const volatile unsigned&>(prefixLength)) == true &&
                AddPartFromResource(resource, reserveRows)) {
                ++count;
            }
            resourceList->GetNext_0xC(pos);
        }
        return count;
    }
    return -1;
}

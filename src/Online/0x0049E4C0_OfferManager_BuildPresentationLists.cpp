extern "C" void _ReadBarrier();
#pragma intrinsic(_ReadBarrier)
class AddInItem {
public:
    int pad[0x134/4];
    unsigned int flags134;
    int pad138[(0x1d0-0x138)/4];
    bool HasFlag(unsigned int mask) const;
};

bool AddInItem::HasFlag(unsigned int mask) const { return (flags134 & mask) != 0; }

namespace std {
template<class T> class vector {
public:
    void push_back(const T& v);
    int pad[4];
};
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    int unkC;
    unsigned int GetCount();
    static T s_default;
};
}

class OfferManager {
public:
    void BuildPresentationLists();

    ECBase::ECDynArray<AddInItem> addIns0;   // +0x00
    int pad10[8];
    std::vector<unsigned int> u30;           // +0x30
    std::vector<unsigned int> u40;           // +0x40
    std::vector<unsigned int> u50;           // +0x50
    std::vector<unsigned int> u60;           // +0x60
};

__forceinline AddInItem& PickElem(ECBase::ECDynArray<AddInItem>* a, AddInItem* first, unsigned int i) {
    if (i < (first == 0 ? 0 : (unsigned int)(a->last - first))) {
        _ReadBarrier();
        return first[i];
    }
    return ECBase::ECDynArray<AddInItem>::s_default;
}
__forceinline AddInItem& PickValue(ECBase::ECDynArray<AddInItem>* a, AddInItem* first, unsigned int i) {
    if (i < (first == 0 ? 0 : (unsigned int)(a->last - first))) {
        _ReadBarrier();
        return a->first[i];
    }
    return ECBase::ECDynArray<AddInItem>::s_default;
}

// FUNCTION: 0x0049E4C0
void OfferManager::BuildPresentationLists()
{
    unsigned int v;
    unsigned int i = 0;
    if (addIns0.GetCount() > 0) {
        int off = 0;
        do {
            AddInItem* first = addIns0.first;
            const AddInItem* p = &PickElem(&addIns0, first, i);
            if (p->HasFlag(1)) {
                v = (unsigned int)&PickValue(&addIns0, first, i);
                u30.push_back(v);
            }
            first = addIns0.first;
            p = &PickElem(&addIns0, first, i);
            if (p->HasFlag(2)) {
                v = (unsigned int)&PickValue(&addIns0, first, i);
                u40.push_back(v);
            }
            first = addIns0.first;
            p = &PickElem(&addIns0, first, i);
            if (p->HasFlag(4)) {
                v = (unsigned int)&PickValue(&addIns0, first, i);
                u50.push_back(v);
            }
            first = addIns0.first;
            p = &PickElem(&addIns0, first, i);
            if (p->HasFlag(8)) {
                v = (unsigned int)&PickValue(&addIns0, first, i);
                u60.push_back(v);
            }
            ++i;
            off += 0x1d0;
        } while (i < addIns0.GetCount());
    }
}

struct AddInItem { char data[0x1d0]; };

namespace std {
template <class T>
struct vector {
    void push_back(T* v);
};
}

namespace ECBase {
template <class T>
class ECDynArray {
public:
    int unk0;
    char* begin;   // +4
    char* end;     // +8
    int unkC;
    void Clear(bool release);
    unsigned int GetCount();
    static AddInItem s_default;
};
}

class OfferManager {
public:
    ECBase::ECDynArray<AddInItem> src;  // +0x00
    std::vector<AddInItem> addIns;      // +0x10
    void SnapshotAddInItems();
};

// FUNCTION: 0x004A3CC0
void OfferManager::SnapshotAddInItems()
{
    std::vector<AddInItem>* list = &addIns;
    ((ECBase::ECDynArray<AddInItem>*)list)->Clear(false);

    for (unsigned int i = 0; i < src.GetCount(); ++i) {
        AddInItem* v;
        if (src.begin == 0 || i >= (unsigned int)((src.end - src.begin) / 0x1d0))
            v = &ECBase::ECDynArray<AddInItem>::s_default;
        else
            v = ((AddInItem*)(*(char* volatile*)&src.begin)) + i;
        list->push_back(v);

    }
}



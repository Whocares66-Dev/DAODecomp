struct AddInItem;
struct Offer;

namespace ECBase {
template <class T>
class ECDynArray {
public:
    void Clear(bool release);
};
}

namespace std {
template <class T>
class vector {
public:
    void _Tidy();
    ~vector() { _Tidy(); }
    int pad[4];
};

template <>
class vector<void*> {
public:
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    int pad[4];
};
}

class OfferManager {
public:
    std::vector<AddInItem> addIn0;     // +0x00
    std::vector<AddInItem> addIn10;    // +0x10
    std::vector<AddInItem> addIn20;    // +0x20
    std::vector<void*> ptr30;          // +0x30
    std::vector<void*> ptr40;          // +0x40
    std::vector<void*> ptr50;          // +0x50
    std::vector<void*> ptr60;          // +0x60
    std::vector<Offer> offers70;       // +0x70
    std::vector<Offer> offers80;       // +0x80
    void ClearAddInItems();
    ~OfferManager();
};

// FUNCTION: 0x004A2AE0
OfferManager::~OfferManager()
{
    ClearAddInItems();
    ((ECBase::ECDynArray<AddInItem>*)((char*)this + 0x10))->Clear(false);
}

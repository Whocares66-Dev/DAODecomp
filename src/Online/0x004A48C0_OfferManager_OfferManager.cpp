// Candidate for 0x004A48C0 OfferManager::OfferManager. Check: python tools/daocheck.py <this file>

struct AddInItem;
struct Offer;

namespace std {
template <class T>
class vector {
public:
    vector(unsigned int count);
    ~vector();
    int pad[4];
};
}

class OfferManager {
public:
    OfferManager();
    void ClearContentLists();
    void ClearAddInItems();
    void LoadOffers();
    void SnapshotAddInItems();
    void ReloadOffers();

    std::vector<AddInItem> addIns0;   // +0x00
    std::vector<AddInItem> addIns1;   // +0x10
    std::vector<AddInItem> addIns2;   // +0x20
    std::vector<unsigned int> u30;    // +0x30
    std::vector<unsigned int> u40;    // +0x40
    std::vector<unsigned int> u50;    // +0x50
    std::vector<unsigned int> u60;    // +0x60
    std::vector<Offer> offers70;      // +0x70
    std::vector<Offer> offers80;      // +0x80
    unsigned char unk90;
    unsigned char unk91;
    int pad92;
    unsigned char unk98;
    unsigned char unk99;
    unsigned char unk9A;
};

// FUNCTION: 0x004A48C0
OfferManager::OfferManager()
    : addIns0(0), addIns1(0), addIns2(0), u30(0), u40(0), u50(0), u60(0), offers70(0), offers80(0)
{
    unk99 = 0;
    LoadOffers();
    SnapshotAddInItems();
    unk90 = 0;
    unk91 = 0;
    unk98 = 0;
    unk9A = 0;
}

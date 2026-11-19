namespace ECBase {
template <class T>
class ECDynArray {
public:
    int unk0;
    int first;
    int last;
    int unkC;
    int Size() const { return first == 0 ? 0 : (last - first) >> 2; }
    void RemoveAt(unsigned int index);
};
}

class OfferManager {
public:
    int pad0[0xC];
    ECBase::ECDynArray<unsigned int> u30;  // +0x30
    ECBase::ECDynArray<unsigned int> u40;  // +0x40
    ECBase::ECDynArray<unsigned int> u50;  // +0x50
    ECBase::ECDynArray<unsigned int> u60;  // +0x60
    void ClearContentLists();
};

// FUNCTION: 0x0049B870
void OfferManager::ClearContentLists()
{
    while (u30.Size() != 0) {
        u30.RemoveAt(0);
    }
    while (u40.Size() != 0) {
        u40.RemoveAt(0);
    }
    while (u50.Size() != 0) {
        u50.RemoveAt(0);
    }
    while (u60.Size() != 0) {
        u60.RemoveAt(0);
    }
}

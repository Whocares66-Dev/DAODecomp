struct OnlineRec24 {
    int id;
    int status;
    int payload[7];
};

namespace ECBase {
template <class T>
class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    int unkC;
    int Size() const { return first == 0 ? 0 : (int)(last - first); }
    T* Base() { return *(T* volatile*)&first; }
    T& operator[](unsigned int index) {
        if (first != 0 && index < (unsigned int)Size()) return *(T*)((char*)this->Base() + index * 0x24);
        return s_default;
    }
    void* At(unsigned int index);
    void RemoveAt(unsigned int index);
    static T s_default;
};
}

class OfferManager {
public:
    void HandleWalletResponse(void* responseText);
    void ParseEntitlementListResponse(void* xmlText);
    void HandlePurchaseResponse(void* responseText);
    void ProcessResponses(void* responses);
};

// FUNCTION: 0x004A1EB0
void OfferManager::ProcessResponses(void* responses)
{
    ECBase::ECDynArray<OnlineRec24>* r = (ECBase::ECDynArray<OnlineRec24>*)responses;
    if (r != 0) {
        for (unsigned int index = r->Size() - 1; (int)index >= 0; index--) {
            switch ((*r)[index].id) {
            case 0x15:
                HandleWalletResponse((char*)r->At(index) + 8);
                break;
            case 0x16:
                HandlePurchaseResponse((char*)r->At(index) + 8);
                break;
            default:
                continue;
            case 0x18:
                ParseEntitlementListResponse((char*)r->At(index) + 8);
                break;
            case 0x19:
                break;
            }
            r->RemoveAt(index);
        }
    }
}

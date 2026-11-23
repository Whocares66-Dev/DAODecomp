#include <vector>
#include <ECMemory/StringAllocator.h>
#include <string>
// These VC8 operations are called out of line in the executable.
template<> std::basic_string<wchar_t, std::char_traits<wchar_t>, ECMemory::StringAllocator<wchar_t> >::basic_string(const std::basic_string<wchar_t, std::char_traits<wchar_t>, ECMemory::StringAllocator<wchar_t> >&);
#include <ECBase/ECString.h>
namespace ECBase {
class Offer;
template<class T>
class ECDynArray : public std::vector<T> {
public:
    __forceinline ECDynArray(unsigned n) : std::vector<T>(n) {}
    using std::vector<T>::_Myfirst;
    using std::vector<T>::_Mylast;
    T* At(unsigned int index);
    void Clear(bool release);
};
class Offer {
public:
    ECBase::ECString unk0;
    ECBase::ECString unk1C;
    ECString unk38;
    char pad54[0x11f];
    unsigned char unk173;
};
}

template<> std::vector<ECBase::Offer>::size_type std::vector<ECBase::Offer>::size() const;
template<> std::vector<ECBase::ECString>::vector(unsigned);
template<> std::vector<ECBase::ECString>::~vector();

class Core {
public:
    template<class T> T* VectorAtOrEmpty(unsigned int index);
};

class OfferManager {
public:
    ECBase::ECDynArray<ECBase::Offer>* GetOfferList();
};

class OnlineFeatures {
public:
    char pad0[0x6d1c];
    OfferManager* offerMgr;
};

class EclipseGame {
public:
    static EclipseGame* Get();
    OnlineFeatures* GetOnlineFeatures();
};

class DADM {
public:
    void AddRequestsForStoreOffers();
    bool IsOfferAvailable(ECBase::Offer* offer);
    bool AddOfferRequest(const ECBase::ECString* s1, ECBase::ECString* s2, ECBase::ECString* s3, ECBase::ECString* s4, bool flag);
    char pad0[0x15b];
    unsigned char unk15b;
    unsigned char unk15c;
};

// Character storage retains the original string locals' /GS treatment.
struct StoreString {
    char storage[sizeof(ECBase::ECString)];
    __forceinline StoreString(const wchar_t* s) { ((ECBase::ECString*)storage)->ECString::ECString(s); }
    __forceinline StoreString(const ECBase::ECString& s) { ((ECBase::ECString*)storage)->ECString::ECString(static_cast<const ECBase::PoolString&>(s)); }
    __forceinline ~StoreString() { ((ECBase::ECString*)storage)->~ECString(); }
    __forceinline ECBase::ECString& text() { return *(ECBase::ECString*)storage; }
};

// A by-value inline parameter gives the region string its own temporary lifetime.
static __forceinline void QueueStoreOffer(DADM* manager, StoreString region, ECBase::ECDynArray<ECBase::Offer>* offers, unsigned index, StoreString& name, bool flag)
{
    manager->AddOfferRequest(&region.text(), &offers->At(index)->unk0, &offers->At(index)->unk1C, &name.text(), flag);
}

// Parses store-offer names and queues an available offer request for each entry.
// FUNCTION: 0x004A8C30
void DADM::AddRequestsForStoreOffers()
{
    if (!EclipseGame::Get() || !EclipseGame::Get())
        return;
    OnlineFeatures* features = EclipseGame::Get()->GetOnlineFeatures();
    if (!features->offerMgr)
        return;
    ECBase::ECDynArray<ECBase::Offer>* offers = features->offerMgr->GetOfferList();
    if (!offers)
        return;

    for (unsigned int index = 0; index < offers->size(); ++index) {
        bool flag = true;
        unsigned char available = offers->At(index)->unk173;
        bool notAvailable = available == 0;
        if ((available && !unk15c) || (notAvailable && !unk15b))
            flag = false;

        if (IsOfferAvailable(offers->At(index))) {
            ECBase::ECDynArray<ECBase::ECString> parts(0);
            offers->At(index)->unk38.Split((void*)L"##", &parts);
            if (parts._Myfirst) {
                int count = parts._Mylast - parts._Myfirst;
                if ((unsigned int)count >= 1) {
                    StoreString name(*((Core*)&parts)->VectorAtOrEmpty<ECBase::ECString>(count - 1));
                    parts.Clear(false);
                    name.text().Split((void*)L"?", &parts);
                    name.text() = *((Core*)&parts)->VectorAtOrEmpty<ECBase::ECString>(0);
                    QueueStoreOffer(this, L"dragonage_na", offers, index, name, flag);
                }
            }
        }
    }
}

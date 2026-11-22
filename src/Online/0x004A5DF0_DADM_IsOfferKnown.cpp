extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
class ECString {
public:
    bool operator==(const ECString& other);
    int unk[7];
};

template<class T>
class ECDynArray {
public:
    unsigned int GetCount();
    static T s_default;
    int unk0;
    T* begin;
    T* end;
    unsigned int Size() const { return begin == 0 ? 0 : (unsigned int)(end - begin); }
    T& vec_at(unsigned int i) {
        if (!(i < Size())) _invalid_parameter_noinfo();
        return begin[i];
    }
    T& GetAt(unsigned int i) {
        if (begin == 0 || !(i < Size())) return s_default;
        return vec_at(i);
    }
};
}

class AddInItem {
public:
    int pad0[0x38 / 4];
    ECBase::ECString name;
    int pad1[(0x1d0 - 0x38 - 0x1c) / 4];
};

class OfferManager {
public:
    ECBase::ECDynArray<AddInItem>* GetAddInItems();
};

class OnlineFeatures {
public:
    int pad0[0x6d1c / 4];
    OfferManager* offerMgr;
};

class EclipseGame {
public:
    static EclipseGame* Get();
    OnlineFeatures* GetOnlineFeatures();
};

class DADM {
public:
    struct OfferEntry {
        ECBase::ECString name;
        ECBase::ECString key;
    };
    int pad0[0x1ac / 4];
    ECBase::ECDynArray<OfferEntry*> offers;
    bool IsOfferKnown(const ECBase::ECString& name, const ECBase::ECString& key, const ECBase::ECString&);
};

// FUNCTION: 0x004A5DF0
bool DADM::IsOfferKnown(const ECBase::ECString& name, const ECBase::ECString& key, const ECBase::ECString&)
{
    bool known = false;
    for (unsigned int i = 0; i < offers.Size(); ++i) {
        OfferEntry* entry = offers.GetAt(i);
        if (entry && entry->name == name && entry->key == key) {
            known = true;
            break;
        }
    }
    if (!known && EclipseGame::Get() != 0) {
        OnlineFeatures* features = EclipseGame::Get()->GetOnlineFeatures();
        if (features->offerMgr != 0) {
            ECBase::ECDynArray<AddInItem>* items = features->offerMgr->GetAddInItems();
            if (items) {
                for (unsigned int i = 0; i < items->GetCount(); ++i) {
                    if (items->GetAt(i).name == key) {
                        known = true;
                        break;
                    }
                }
            }
        }
    }
    return known;
}

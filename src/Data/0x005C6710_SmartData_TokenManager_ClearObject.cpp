namespace ECBase {
template<class K, class V>
class ECHashMap {
public:
    V* Find(K* key);
};
}

struct SmartObject {
    virtual void Slot0();
    virtual void Slot1(int flags);
};

class TokenHashMapStub {
public:
    ECBase::ECHashMap<unsigned int, SmartObject*>* GetAddress_0xC();
};

namespace SmartData {
class TokenManager {
public:
    int unk0;
    TokenHashMapStub TokenManager_data;
    void RemoveRoot(unsigned int key);
    void ClearObject(unsigned int hash);
};
}

// FUNCTION: 0x005C6710
void SmartData::TokenManager::ClearObject(unsigned int hash)
{
    SmartObject** slot = TokenManager_data.GetAddress_0xC()->Find(&hash);
    SmartObject* obj = *slot;
    if (obj != 0) {
        RemoveRoot(hash);
        obj->Slot1(1);
    }
}

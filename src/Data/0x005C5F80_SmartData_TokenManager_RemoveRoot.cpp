// Candidate for 0x005C5F80 SmartData::TokenManager::RemoveRoot.

struct Stub {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void RemoveRootSlot(unsigned int key);
};

namespace SmartData {
class TokenManager {
public:
    int unk0;
    Stub TokenManager_data;
    void RemoveRoot(unsigned int key);
};
}

// FUNCTION: 0x005C5F80
void SmartData::TokenManager::RemoveRoot(unsigned int key)
{
    TokenManager_data.RemoveRootSlot(key);
}

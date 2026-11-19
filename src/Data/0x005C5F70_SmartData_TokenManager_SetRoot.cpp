namespace SmartData {
class TokenManagerSub {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void SetRootSlot3(unsigned int key, void* attribute);
};

class TokenManager {
public:
    int unk0;
    TokenManagerSub TokenManager_data;
    void SetRoot(unsigned int key, void* attribute);
};
}

// FUNCTION: 0x005C5F70
void SmartData::TokenManager::SetRoot(unsigned int key, void* attribute)
{
    TokenManager_data.SetRootSlot3(key, attribute);
}

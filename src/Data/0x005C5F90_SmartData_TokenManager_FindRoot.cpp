// Candidate for 0x005C5F90 SmartData::TokenManager::FindRoot.

struct Stub {
    void* CallVirtualSlot0(unsigned int key);
};

namespace SmartData {
class TokenManager {
public:
    int unk0;
    Stub TokenManager_data;
    void* FindRoot(unsigned int key);
};
}

// FUNCTION: 0x005C5F90
void* SmartData::TokenManager::FindRoot(unsigned int key)
{
    return TokenManager_data.CallVirtualSlot0(key);
}

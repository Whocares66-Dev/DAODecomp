void* __cdecl operator_new(unsigned int size);

namespace SmartData {
class TokenManager {
public:
    TokenManager();
    int unk0;
    int pad0[(0xa8 - 4) / 4];
    static TokenManager* Get();
};
}

extern SmartData::TokenManager* g_tokenManager;

// FUNCTION: 0x00455BF0
SmartData::TokenManager* SmartData::TokenManager::Get()
{
    if (g_tokenManager == 0) {
        g_tokenManager = new TokenManager();
    }
    return g_tokenManager;
}

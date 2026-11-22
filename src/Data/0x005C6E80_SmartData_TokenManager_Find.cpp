#include "SmartData/TokenPath.h"  // verified class header (tools/adopt.py)
namespace SmartData {
class TokenManager {
public:
    int unk0;
    void* ResolvePath(const TokenPath& path, void* trail);
    void* Find(void* param_1, void* param_2);
};
}

// FUNCTION: 0x005C6E80
void* SmartData::TokenManager::Find(void* param_1, void* param_2)
{
    return ResolvePath(TokenPath(*(const std::wstring*)param_1, 0x2e), param_2);
}


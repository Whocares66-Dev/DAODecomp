namespace std {
    class wstring {
    public:
        int unk[7];
        ~wstring();
    };
}

namespace SmartData {
class TokenPath {
public:
    std::wstring text;
    int pad[(0x8c - 0x1c) / 4];
    TokenPath(const std::wstring* path, int separatorMode);
};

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
    return ResolvePath(TokenPath((const std::wstring*)param_1, 0x2e), param_2);
}


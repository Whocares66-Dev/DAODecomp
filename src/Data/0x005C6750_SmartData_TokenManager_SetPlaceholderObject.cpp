// Candidate for 0x005C6750 SmartData::TokenManager::SetPlaceholderObject.

namespace SmartData {
class SmartObject {
public:
    int unk0[0x58 / 4];
};

class TokenManager {
public:
    int unk0[0x50 / 4];
    SmartObject placeholder;
    void SetObject(unsigned int key, SmartObject* obj);
    void SetPlaceholderObject(unsigned int key);
};
}

// FUNCTION: 0x005C6750
void SmartData::TokenManager::SetPlaceholderObject(unsigned int key)
{
    SetObject(key, &placeholder);
}

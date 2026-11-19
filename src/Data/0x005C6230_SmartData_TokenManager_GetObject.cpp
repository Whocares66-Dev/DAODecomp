namespace SmartData {
class Attribute {
public:
    void* Get();
};

class TokenManager {
public:
    void* FindRoot(unsigned int key);
    void* GetObject(unsigned int key);
};
}

// FUNCTION: 0x005C6230
void* SmartData::TokenManager::GetObject(unsigned int key)
{
    Attribute* root = (Attribute*)FindRoot(key);
    return root->Get();
}

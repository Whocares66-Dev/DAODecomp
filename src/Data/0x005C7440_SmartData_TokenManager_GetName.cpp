namespace SmartData {
class TokenManager {
public:
    static int s_name;
    int* GetName();
};
}
// FUNCTION: 0x005C7440
int* SmartData::TokenManager::GetName()
{
    return &s_name;
}

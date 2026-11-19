namespace Eclipse {
class DAThreadManager {
public:
    char pad0[0x68];
    bool f;
    bool IsMultithreaded();
};
}
// FUNCTION: 0x00401020
bool Eclipse::DAThreadManager::IsMultithreaded()
{
    return f;
}

class CNetLayer {
public:
    CNetLayer();
    static void* CreateInstance();
private:
    char pad0[0x43250];
};

// FUNCTION: 0x00A35860
void* CNetLayer::CreateInstance()
{
    return new CNetLayer();
}

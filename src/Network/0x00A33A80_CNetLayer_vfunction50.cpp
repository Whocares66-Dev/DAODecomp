class CNetLayer {
public:
    int vfunction50(unsigned int code);
private:
    int pad0[0x43208 / 4];
    int windowState1;
    int windowState2;
};

// FUNCTION: 0x00A33A80
int CNetLayer::vfunction50(unsigned int code)
{
    if (code == 0x20)
        return windowState2;
    if (code == 0x10)
        return windowState1;
    return 0;
}

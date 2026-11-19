namespace D3DDriver {
class D3DGraphicsDriverManager {
public:
    char pad0[0x40];
    int unk40;
    void ReleaseDriver();
};
}
// FUNCTION: 0x00865410
void D3DDriver::D3DGraphicsDriverManager::ReleaseDriver()
{
    unk40 -= 1;
}

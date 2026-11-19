class DADM {
public:
    char pad0[0x21];
    bool unk21;
    void ClearBusy(int a0);
};
// FUNCTION: 0x004A54F0
void DADM::ClearBusy(int a0)
{
    unk21 = false;
}

class DADM {
public:
    char pad0[0x21];
    bool unk21;
    void SetBusy();
};
// FUNCTION: 0x004A54E0
void DADM::SetBusy()
{
    unk21 = true;
}

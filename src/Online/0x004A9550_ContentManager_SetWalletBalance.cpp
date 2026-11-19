// Candidate for 0x004A9550 ContentManager::SetWalletBalance.

class WalletObject {
public:
    virtual void unk0();
    virtual void unk1();
    virtual void unk2();
    virtual void unk3();
    virtual void unk4();
    virtual void unk5();
    virtual void unk6();
    virtual void unk7();
    virtual void unk8();
    virtual void unk9();
    virtual void unk10();
    virtual void unk11();
    virtual void unk12();
    virtual void unk13();
    virtual void unk14();
    virtual void unk15();
    virtual void unk16();
    virtual void unk17();
    virtual void unk18();
    virtual void unk19();
    virtual void unk20();
    virtual void unk21(int value);
};

class ContentManager {
public:
    int pad0[0x18c / 4];
    WalletObject wallet;
    void SetWalletBalance(int value);
};

// FUNCTION: 0x004A9550
void ContentManager::SetWalletBalance(int value)
{
    wallet.unk21(value);
}

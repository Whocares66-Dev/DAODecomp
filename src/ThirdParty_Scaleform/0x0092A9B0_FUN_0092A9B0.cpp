// Returns the i-th 48-byte entry of the table at +0x8F8, or null for i > 3.
class GFxStub {
public:
    int pad[0x8f8 / 4];
    void* GetEntry(unsigned i);
};

// FUNCTION: 0x0092A9B0
void* GFxStub::GetEntry(unsigned i)
{
    if (i >= 4) {
        return 0;
    }
    return (char*)this + i * 0x30 + 0x8f8;
}

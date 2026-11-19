class TexManager {
public:
    static unsigned int LargestPowerOfTwoBelow(unsigned int n);
};

// FUNCTION: 0x0084B1B0
unsigned int TexManager::LargestPowerOfTwoBelow(unsigned int n)
{
    unsigned int uVar1 = 1;
    unsigned int uVar2 = 2;
    if (uVar2 >= n) {
        return uVar1;
    }
    do {
        uVar2 = uVar2 * 2;
        uVar1 = uVar1 * 2;
    } while (uVar2 < n);
    return uVar1;
}

// Candidate for 0x00A41080 CNetLayerInternal::GetLocalAddressCount.

class CNetLayerInternal {
public:
    char pad0[0x44];
    int localAddressesFilled;
    int localAddressCount;
    int FillLocalAddressList(int kind);
    int GetLocalAddressCount(int kind);
};

// FUNCTION: 0x00A41080
int CNetLayerInternal::GetLocalAddressCount(int kind)
{
    if (kind == 1) {
        if (localAddressesFilled == 0) {
            FillLocalAddressList(1);
            if (localAddressesFilled == 0)
                return 0;
        }
        return localAddressCount;
    }
    return 0;
}

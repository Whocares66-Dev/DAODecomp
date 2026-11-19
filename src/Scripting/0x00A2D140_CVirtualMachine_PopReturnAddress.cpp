// Candidate for 0x00A2D140 CVirtualMachine::PopReturnAddress.

class CVirtualMachine
{
public:
    int pad0[0x1750 / 4];
    int returnDepth;
    int pad1[(0x175C - 0x1754) / 4];
    int returnAddresses[128];
    int PopReturnAddress(int* outValue);
};

// FUNCTION: 0x00A2D140
int CVirtualMachine::PopReturnAddress(int* outValue)
{
    returnDepth = returnDepth - 1;
    if (returnDepth < 0) {
        returnDepth = 0;
        return 0;
    }
    *outValue = returnAddresses[returnDepth];
    return 1;
}

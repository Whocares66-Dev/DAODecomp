// Candidate for 0x00A2D180 CVirtualMachine::PushReturnAddress. Check: python tools/daocheck.py <this file>

class CVirtualMachine
{
public:
    int pad0[0x1750 / 4];
    int returnDepth;
    int pad1[(0x175C - 0x1754) / 4];
    int returnAddresses[128];
    bool PushReturnAddress(int value);
};

// FUNCTION: 0x00A2D180
bool CVirtualMachine::PushReturnAddress(int value)
{
    returnAddresses[returnDepth] = value;
    returnDepth = returnDepth + 1;
    return returnDepth < 0x80;
}

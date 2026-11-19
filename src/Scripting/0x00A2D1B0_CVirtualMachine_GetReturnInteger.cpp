// Candidate for 0x00A2D1B0 CVirtualMachine::GetReturnInteger.

class CVirtualMachine
{
public:
    int pad0[0x58 / 4];
    int returnType;
    int returnValue;
    int GetReturnInteger(int* outType, int* outValue);
};

// FUNCTION: 0x00A2D1B0
int CVirtualMachine::GetReturnInteger(int* outType, int* outValue)
{
    if (returnType != 3) {
        return 0;
    }
    *outType = 3;
    *outValue = returnValue;
    return 1;
}

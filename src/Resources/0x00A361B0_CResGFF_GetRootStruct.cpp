// Candidate for 0x00A361B0 CResGFF::GetRootStruct.

class CResGFF {
public:
    static int __stdcall GetRootStruct(unsigned int* structHandle);
};

// FUNCTION: 0x00A361B0
int __stdcall CResGFF::GetRootStruct(unsigned int* structHandle)
{
    if (structHandle == 0) {
        return 0;
    }
    *structHandle = 0;
    return 1;
}

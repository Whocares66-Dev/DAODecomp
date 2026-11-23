namespace NXU { char* EnumToString(int value); }
// FUNCTION: 0x0089D2A0 NXU::EnumToString
char* NXU::EnumToString(int value) {
    char* result = 0;
    switch (value) {
    case 0: result = "NX_SCT_RIGIDBODY"; break;
    case 1: return "NX_SCT_FLUID";
    case 2: return "NX_SCT_CLOTH";
    }
    return result;
}
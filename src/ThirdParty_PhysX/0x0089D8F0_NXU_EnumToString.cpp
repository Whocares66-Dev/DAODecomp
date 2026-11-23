namespace NXU { char* EnumToString(int value); }
// FUNCTION: 0x0089D8F0 NXU::EnumToString
char* NXU::EnumToString(int value) {
    char* result = 0;
    switch (value) {
    case 0: result = "NX_TIMESTEP_FIXED"; break;
    case 1: return "NX_TIMESTEP_VARIABLE";
    }
    return result;
}

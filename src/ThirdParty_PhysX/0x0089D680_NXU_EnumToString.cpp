namespace NXU { char* EnumToString(int value); }
// FUNCTION: 0x0089D680 NXU::EnumToString
char* NXU::EnumToString(int value) {
    char* result = 0;
    switch (value) {
    case 1: result = "NX_MF_FLIPNORMALS"; break;
    case 2: result = "NX_MF_16_BIT_INDICES"; break;
    case 4: result = "NX_MF_HARDWARE_MESH"; break;
    }
    return result;
}

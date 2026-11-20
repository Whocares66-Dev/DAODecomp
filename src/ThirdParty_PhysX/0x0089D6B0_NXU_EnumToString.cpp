namespace NXU { char* EnumToString(int value); }
// FUNCTION: 0x0089D6B0 NXU::EnumToString
char* NXU::EnumToString(int value) {
    char* result = 0;
    switch (value) {
    case 1: result = "NX_HF_NO_BOUNDARY_EDGES"; break;
    }
    return result;
}

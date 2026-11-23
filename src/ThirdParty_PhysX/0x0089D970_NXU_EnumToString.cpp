namespace NXU { char* EnumToString(int value); }
// FUNCTION: 0x0089D970 NXU::EnumToString
char* NXU::EnumToString(int value) {
    char* result = 0;
    switch (value) {
    case 0: result = "NX_SIMULATION_SW"; break;
    case 1: result = "NX_SIMULATION_HW"; break;
    }
    return result;
}

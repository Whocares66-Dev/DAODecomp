namespace NXU { char* EnumToString(int value); }
// FUNCTION: 0x0089D5D0 NXU::EnumToString
char* NXU::EnumToString(int value) {
    char* result = 0;
    switch (value) {
    case 0: result = "NX_X"; break;
    case 1: return "NX_Y";
    case 2: return "NX_Z";
    }
    return result;
}

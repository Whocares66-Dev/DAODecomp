namespace NXU { char* EnumToString(int value); }
// FUNCTION: 0x0089D460 NXU::EnumToString
char* NXU::EnumToString(int value) {
    char* result = 0;
    switch (value) {
    case 0: result = "NX_BP_TYPE_SAP_SINGLE"; break;
    case 1: return "NX_BP_TYPE_SAP_MULTI";
    }
    return result;
}


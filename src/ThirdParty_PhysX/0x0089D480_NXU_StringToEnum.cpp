namespace NXU { bool StringToEnum(char* name, int* value); }
int _stricmp(const char* a, const char* b);
// FUNCTION: 0x0089D480 NXU::StringToEnum
bool NXU::StringToEnum(char* name, int* value) {
    bool result = false;
    if (name != 0) {
        if (_stricmp(name, "NX_BP_TYPE_SAP_SINGLE") == 0) {
            *value = 0;
            result = true;
        } else if (_stricmp(name, "NX_BP_TYPE_SAP_MULTI") == 0) {
            *value = 1;
            result = true;
        }
    }
    return result;
}

struct Record { int pad[0x10c / 4]; char first[0x80]; char second[0x20]; };
namespace DirtySDK { char* ds_strnzcpy(char* dst, const char* src, unsigned count); }
// FUNCTION: 0x00A1D890
void FUN_00A1D890(Record* record, const char* first, const char* second) {
    DirtySDK::ds_strnzcpy(record->first, first, 0x80);
    DirtySDK::ds_strnzcpy(record->second, second, 0x20);
}

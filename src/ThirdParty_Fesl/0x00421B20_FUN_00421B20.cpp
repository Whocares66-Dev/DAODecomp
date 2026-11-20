extern int sprintf(char*, const char*, ...);

struct TagInput {
    int FUN_0041FC40(char* key);
};
struct TagStore {
    TagInput* data;
    int index;
    bool FUN_00421B20(char* out, int size);
};
namespace DirtySDK { void TagFieldGetString(int field, char* out, int size, const char* name); }
extern const char DAT_00ADFF52[];
extern const char DAT_00AE2AAC[];

// FUNCTION: 0x00421B20
bool TagStore::FUN_00421B20(char* out, int size) {
    int local[16];
    sprintf((char*)local, DAT_00AE2AAC, index);
    int field = data->FUN_0041FC40((char*)local);
    if (field != 0) {
        DirtySDK::TagFieldGetString(field, out, size, DAT_00ADFF52);
        index++;
        return 1;
    }
    *out = 0;
    return 0;
}


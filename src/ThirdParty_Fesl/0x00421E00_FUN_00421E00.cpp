struct TagInput { int FUN_0041FC40(const char* key); };
struct Result { TagInput* unk00; char value[0x100]; Result* FUN_00421E00(TagInput* input); };
namespace DirtySDK { void TagFieldGetString(const char*, char*, int, const char*); }
extern const char DAT_00AE2BA0[];
extern const char DAT_00ADFF52[];
// Reads a string field from the input, or clears the output when the field is absent.
// FUNCTION: 0x00421E00
Result* Result::FUN_00421E00(TagInput* input) {
    unk00 = input;
    char* out = value;
    int found = input->FUN_0041FC40(DAT_00AE2BA0);
    if (found != 0) DirtySDK::TagFieldGetString((const char*)found, out, 0x100, DAT_00ADFF52);
    else out[0] = 0;
    return this;
}


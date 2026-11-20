struct TagField { int FUN_0041FC40(const char* name); };
namespace DirtySDK { int TagFieldGetNumber(int value, int defaultValue); }
struct Result { int value; TagField* field; Result* FUN_00421D00(TagField*); };
// Initializes the value from the userInfo tag field.
// FUNCTION: 0x00421D00
Result* Result::FUN_00421D00(TagField* field) {
    value = 0;
    this->field = field;
    int v = field->FUN_0041FC40("userInfo.[]");
    value = v ? DirtySDK::TagFieldGetNumber(v, 0) : 0;
    return this;
}



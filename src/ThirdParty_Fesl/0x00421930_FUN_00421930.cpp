struct TagField { int FUN_0041FC40(const char* name); };
namespace DirtySDK { int TagFieldGetNumber(int value, int defaultValue); }
struct CountryList {
    TagField* field;
    int unk4;
    int number;
    CountryList* FUN_00421930(TagField*);
};
// Initializes the countryList.[] number.
// FUNCTION: 0x00421930
CountryList* CountryList::FUN_00421930(TagField* field) {
    this->field = field;
    int value = field->FUN_0041FC40("countryList.[]");
    number = value ? DirtySDK::TagFieldGetNumber(value, 0) : 0;
    unk4 = 0;
    return this;
}

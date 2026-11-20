struct FeslObject { int FUN_0041FC40(const char* name); };
namespace DirtySDK { int TagFieldGetNumber(int value, int defaultValue); }
struct StatIter {
    FeslObject* field;
    int value;
    int unk8;
    StatIter* FUN_004233C0(FeslObject* field);
};
// FUNCTION: 0x004233C0
StatIter* StatIter::FUN_004233C0(FeslObject* field) {
    this->field = field;
    this->unk8 = 0;
    int v = field->FUN_0041FC40("stats.[]");
    int result;
    if (v) {
        result = DirtySDK::TagFieldGetNumber(v, 0);
    } else {
        result = 0;
    }
    this->value = result;
    return this;
}

class FeslDate {
public:
    int FUN_0041DD20(const FeslDate& other) const;
    bool vfunction6(const FeslDate* other);
};

// FUNCTION: 0x00422B80
bool FeslDate::vfunction6(const FeslDate* other) {
    return other->FUN_0041DD20(*this) < 0;
}

// Candidate for 0x00989B20 FUN_00989B20. Check: python tools/daocheck.py <this file>
// Calls the element function of the array held in *this when the index is in range.

class GArr;

class GArr {
public:
    int unk0;
    unsigned int count;
    void FUN_00989720(int index);
};

class GIndexHolder {
public:
    GArr* arr;
    int index;
    // Calls arr->FUN_00989720(index) when 0 <= index < arr->count.
    void FUN_00989B20();
};

// FUNCTION: 0x00989B20
void GIndexHolder::FUN_00989B20() {
    int i = index;
    if (i >= 0 && (unsigned int)i < arr->count) {
        arr->FUN_00989720(i);
    }
}

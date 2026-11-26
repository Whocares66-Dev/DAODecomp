struct FeslUnknown_00433250 {
    int unk00;
    int* begin;
    int* end;
    int FUN_00433250();
};

// Counts the number of 4-byte elements in [begin, end).
// FUNCTION: 0x00433250
int FeslUnknown_00433250::FUN_00433250()
{
    int count = 0;
    for (int* p = begin; p != end; ++p)
        ++count;
    return count;
}

// Candidate for 0x0042A210 FUN_0042A210. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

// FUNCTION: 0x0042A210
unsigned int* LowerBoundU32(unsigned int* first, unsigned int* last, const unsigned int& val)
{
    int count = last - first;
    while (count > 0) {
        int half = count >> 1;
        unsigned int* mid = first + half;
        if (*mid < val) {
            first = mid + 1;
            count = count - half - 1;
        } else {
            count = half;
        }
    }
    return first;
}

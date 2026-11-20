struct FeslContainer { char pad0[0x0c]; int* first; int* last; void FUN_004332E0(int value); };
// Searches the pointer range and clears the matching entry.
// FUNCTION: 0x004332E0
void FeslContainer::FUN_004332E0(int value) {
    if (value) {
        int* p = first;
        if (p != last) {
            do {
                if (*p == value) { *p = 0; return; }
                ++p;
            } while (p != last);
        }
    }
}

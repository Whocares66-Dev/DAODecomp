struct FeslContainer {
    int pad0[19];
    int* first;
    int* last;
    void Remove(int value);
};

// Removes a matching value from the container's first slot.
// FUNCTION: 0x00433310
void FeslContainer::Remove(int value) {
    if (value != 0) {
        int* p = first;
        if (p != last) {
            for (;;) {
                if (*p == value)
                    break;
                ++p;
                if (p != last)
                    continue;
                else
                    return;
            }
            *p = 0;
        }
    }
}

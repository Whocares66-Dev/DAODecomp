struct GImageInfo {
    int unk00[5];
    struct ChangeHandlerData {
        int unk00;
        int unk04;
        int unk08;
        int unk0C;
    } ChangeHandler_data;
    int vfunction2();
};

// Returns the cached value, or the value from the change-handler data.
// FUNCTION: 0x0090D020
int GImageInfo::vfunction2() {
    int value = ChangeHandler_data.unk08;
    if (value == 0) {
        int* data = &ChangeHandler_data.unk04;
        if (*data != 0)
            return *(int*)((char*)*data + 0x14);
        value = 0;
    }
    return value;
}

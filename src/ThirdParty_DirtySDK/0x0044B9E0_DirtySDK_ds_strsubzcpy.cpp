namespace DirtySDK {
// FUNCTION: 0x0044B9E0
int ds_strsubzcpy(char* destination, int size, char* source, int count) {
    char* dst = destination;
    char* src = source;
    int i = 0;
    --size;
    if (size >= 0) {
        for (; i < count; ++i) {
            if (i >= size || src[i] == 0) break;
            dst[i] = src[i];
        }
        dst[i] = 0;
    }
    return i;
}
}

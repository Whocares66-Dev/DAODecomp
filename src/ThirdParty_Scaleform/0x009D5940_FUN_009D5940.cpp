struct FUN_009D5940 {
    int unk00[2]; unsigned count; int unk0C[2]; float** pages;
    void update(float scaleX, float scaleY, float offsetX, float offsetY);
};
// FUNCTION: 0x009D5940
void FUN_009D5940::update(float scaleX, float scaleY, float offsetX, float offsetY) {
    unsigned i = 0;
    if (i < count) {
        do {
            float* pair = pages[i >> 8] + (i & 0xff) * 2;
            float x = pair[0] * scaleX;
            pair[0] = x + offsetX;
            float y = pair[1] * scaleY;
            pair[1] = y + offsetY;
            ++i;
        } while (i < count);
    }
}

struct FxArchive {
    void FUN_00A0C790(void* buffer, unsigned int count);
};

// Reverses the byte order of each four-byte archive value in place.
// FUNCTION: 0x00A0C790
void FxArchive::FUN_00A0C790(void* buffer, unsigned int count)
{
    typedef unsigned char WordBytes[4];
    WordBytes* words = static_cast<WordBytes*>(buffer);
    for (unsigned int i = 0; i < count; ++i) {
        unsigned int left = 0;
        unsigned int right = 3;
        do {
            words[i][left] ^= words[i][right];
            words[i][right] ^= words[i][left];
            words[i][left] ^= words[i][right];
            ++left;
            --right;
        } while (left < right);
    }
}

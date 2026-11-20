struct FUN_009DCA00_context {
    unsigned char pad[0x3b0]; struct Tables { unsigned char a[256], b[256], c[256]; } tables;
    void FUN_009DCA00(unsigned char* input, unsigned char* output, unsigned int count);
};

// Adds five lookup-table contributions for each input byte.
// FUNCTION: 0x009DCA00
void FUN_009DCA00_context::FUN_009DCA00(unsigned char* input,
                                        unsigned char* output, unsigned int count) {
    if (count > 4) {
        unsigned char* base = (unsigned char*)this;
        unsigned int i = 4;
        input += 2;

        do {
            unsigned char index = *input;
            Tables* entry = (Tables*)((unsigned char*)&tables + index);

            output[0] += entry->c[0];
            output[1] += entry->b[0];
            output[2] += entry->a[0];
            output[3] += entry->b[0];
            
            output[4] += entry->c[0];
            ++input;
            ++i;
            ++output;
        } while (i < count);
    }
}















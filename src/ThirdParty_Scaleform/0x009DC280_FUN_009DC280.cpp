struct Output {
    int words[9];
    unsigned char tail;
};

struct FUN_009DC280 {
    int pad[3];
    int values[9];
    unsigned char tail;

    void Copy(Output* out);
};

// FUNCTION: 0x009DC280
void FUN_009DC280::Copy(Output* out) {
    out->words[0] = values[0];
    out->words[1] = values[1];
    out->words[2] = values[2];
    out->words[3] = values[3];
    out->words[4] = values[4];
    out->words[5] = values[5];
    out->words[6] = values[6];
    out->words[7] = values[7];
    out->words[8] = values[8];
    out->tail = tail;
}

struct GFxStream {
    char pad0[0x15];
    unsigned char unk15;
    char pad16[0x12];
    int position;
    int end;
    int unk30;
    const unsigned char* data;

    bool FUN_00915C40(int count);
};

struct GFxLoadProcess {
    char pad0[0x30];
    GFxStream internal;
    char pad68[0x310 - 0x68];
    GFxStream* active;

    unsigned short FUN_009CE190();
};

// Reads a little-endian word from the active stream and consumes its two bytes.
// FUNCTION: 0x009CE190
unsigned short GFxLoadProcess::FUN_009CE190() {
    GFxStream* stream = active ? active : &internal;
    stream->unk15 = 0;
    if (stream->end - stream->position < 2)
        stream->FUN_00915C40(2);
    unsigned short value = (stream->data[stream->position + 1] << 8) | stream->data[stream->position];
    stream->position += 2;
    return value;
}

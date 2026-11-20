typedef struct { void FUN_0090F970(const char*); } Value;

// Encodes bytes as escaped percent sequences and appends them to the stream.
// FUNCTION: 0x009309B0
void FUN_009309B0(const unsigned char* input, unsigned int length, Value* stream, const unsigned int* mask)
{
    char buffer[99];
    char* out = buffer;
    unsigned int i = 0;
    if (length > 0) {
        do {
            int b = input[i];
            int v = b;
            if (out + 4 >= buffer + 99) {
                *out = 0;
                stream->FUN_0090F970(buffer);
                out = buffer;
            }
            if (v < 0x80 && (mask[v / 32] & (1U << (b % 32))) != 0) {
                *out = b;
            } else {
                int high = v / 16; *out++ = '%';
                *out++ = (char)(((high) <= 9 ? 48U : 55U) + (high));
                *out = (char)(((v % 16) <= 9 ? 48U : 55U) + (v % 16));
            }
            ++i;
            ++out;
        } while (i < length);
    }
    *out = 0;
    stream->FUN_0090F970(buffer);
}







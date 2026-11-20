// Candidate for 0x009431F0 FUN_009431F0. Check: python tools/daocheck.py <this file>
// Sums the float field of an array of 8-byte entries held by the object (entries at +0, count at +4).

struct SumEntry { int key; float value; };
struct SumHolder { SumEntry* entries; int count; };

// Returns the sum of the values of the entries, one float store per addition.
// FUNCTION: 0x009431F0
float __fastcall FUN_009431F0(SumHolder* h)
{
    float sum = 0.0f;
    int count = h->count;
    unsigned i = 0;
    if (count >= 4) {
        int rounds = (unsigned)(count - 4) >> 2;
        float* pf = (float*)((char*)h->entries + 0xc);
        rounds = rounds + 1;
        i = rounds * 4;
        do {
            sum = pf[-2] + sum;
            sum = sum + pf[0];
            sum = sum + pf[2];
            sum = sum + pf[4];
            pf += 8;
            --rounds;
        } while (rounds != 0);
    }
    if (i < (unsigned)count) {
        float* pf = (float*)((char*)h->entries + 4 + i * 8);
        int left = count - (int)i;
        do {
            sum = *pf + sum;
            pf += 2;
            --left;
        } while (left != 0);
    }
    return sum;
}

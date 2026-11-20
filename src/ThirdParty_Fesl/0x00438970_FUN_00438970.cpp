// Candidate for 0x00438970 FUN_00438970. Check: python tools/daocheck.py <this file>

struct Record { int begin, end; int unk8[23]; };
struct Key
{
    int begin;
    int end;
};

int __cdecl memcmp(void* a, void* b, unsigned int count);

// Finds the lower bound of a byte string in sorted 100-byte records.
// FUNCTION: 0x00438970
Record* FUN_00438970(Record* first, Record* last, Key* key)
{
    int count = last - first;
    if (count > 0) {
        int b = key->begin;
        int e = key->end;
        int length = e - b;
        while (count > 0) {
            int half = count >> 1;
            Record* mid = first + half;
            int a = *(int*)mid;
            int mlen = mid->end - a;
            int* pn = (length < mlen) ? &length : &mlen;
            int c = memcmp((void*)a, (void*)b, *pn);
            if (c == 0) {
                if (mlen < length)
                    c = -1;
                else
                    c = (mlen > length);
            }
            if (c < 0) {
                first = mid + 1;
                count = count + (-1 - half);
            } else {
                count = half;
            }
        }
    }
    return first;
}


// Lower-bound binary search over 0x88-byte records whose first two words are a
// byte range, ordered by memcmp then length, against a key range.

int __cdecl memcmp(void* a, void* b, unsigned int count);

struct Span {
    char* first;
    char* last;
};

struct Record {
    char* first;
    char* last;
    int pad[0x20];
};

template<class T> __forceinline const T& Min(const T& a, const T& b) { return (b < a) ? b : a; }

__forceinline int CompareRange(char* a, const int& la, char* b, const int& lb)
{
    char* bb = b;
    const int& m = Min(la, lb);
    int r = memcmp(a, bb, m);
    if (r != 0) return r;
    return la < lb ? -1 : (la > lb ? 1 : 0);
}

__forceinline Record* SearchRange(Record*& first, int& n, char*& b, int& lb)
{
    if (n > 0) {
        do {
            int half = n >> 1;
            Record* mid = first + half;
            char* a = mid->first;
            char* a2 = mid->last;
            int la = (int)a2 - (int)a;
            if (CompareRange(a, la, b, lb) < 0) {
                first = mid + 1;
                n = n - 1 - half;
            } else {
                n = half;
            }
        } while (n > 0);
    }
    return first;
}

// FUNCTION: 0x004388A0
Record* FUN_004388A0(Record* first, Record* end, Span* key)
{
    int n = end - first;
    if (n > 0) {
        char* b = key->first;
        int lb = key->last - b;
        return SearchRange(first, n, b, lb);
    }
    return first;
}

// Candidate for 0x004C0350 WideEqualNoCase.

// FUNCTION: 0x004C0350
bool WideEqualNoCase(const wchar_t* a, const wchar_t* b, unsigned count)
{
    unsigned i = 0;
    if (count > 0) {
        const wchar_t* pb = b;
        int off = (int)a - (int)pb;
        do {
            wchar_t ca = *(const wchar_t*)((const char*)pb + off);
            wchar_t cb = pb[0];
            if (ca != cb) {
                if ((unsigned short)(ca - 0x41) <= 0x19) {
                    ca = ca + 0x20;
                }
                if ((unsigned short)(cb - 0x41) <= 0x19) {
                    cb = cb + 0x20;
                }
                if (ca != cb) {
                    return false;
                }
            }
            ++i;
            ++pb;
        } while (i < count);
    }
    return true;
}

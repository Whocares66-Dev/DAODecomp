// Allocates a rectangle in the current row, advancing to the next row when needed.
// FUNCTION: 0x009DC840
bool __fastcall FUN_009DC840(unsigned* p, void*, unsigned w, unsigned h, unsigned* x, unsigned* y) {
    if (p[2] + w <= p[0] && p[3] + h <= p[1]) {
        *x = p[2];
        *y = p[3];
        p[2] += w;
        if (h > p[4]) p[4] = h;
        return true;
    }
    p[3] += p[4];
    if (p[3] + h <= p[1]) {
        *x = 0;
        *y = p[3];
        p[2] = w;
        p[4] = h;
        return true;
    }
    return false;
}


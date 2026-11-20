// Binary-searches a paged array of eight-byte records by its 16-bit key.
// FUNCTION: 0x0095EC40
int __fastcall FUN_0095EC40(int* self, void*, unsigned short key)
{
    int high = self[5] - 1;
    int low = 0;
    if (high >= 0) {
        unsigned base = self[6];
        unsigned char** pages = *(unsigned char***)(self[4] + 12);
        do {
            int mid = (low + high) / 2;
            unsigned pos = base + mid * 8;
            unsigned int value = (pages[(pos + 1) >> 12][(pos + 1) & 4095] << 8) | pages[pos >> 12][pos & 4095];
            if (key == value) return mid;
            if (key < value) high = mid - 1;
            else low = mid + 1;
        } while (low <= high);
    }
    return -1;
}

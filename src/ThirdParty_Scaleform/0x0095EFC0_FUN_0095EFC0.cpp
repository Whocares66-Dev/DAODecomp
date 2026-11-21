struct Entry { unsigned short key, value; };
struct Array {
    Entry* data; int size;
    __forceinline Entry& operator[](int i) { return data[i]; }
};
__forceinline void Swap(Entry& a, Entry& b) { Entry t = a; a = b; b = t; }
// Sorts entries by their unsigned 16-bit keys.
// FUNCTION: 0x0095EFC0
void FUN_0095EFC0(Array* a, int unused, int end) {
    int stack[80];
    if (!end) end = a->size;
    if (end >= 2) {
        int* top = stack; int start = 0; int left, right;
        do {
            if (end - start > 9) {
                int mid = (end - start) / 2 + start;
                Swap((*a)[start], (*a)[mid]);
                right = end - 1; left = start + 1;
                if ((*a)[right].key < (*a)[left].key) Swap((*a)[right], (*a)[left]);
                if ((*a)[start].key < (*a)[left].key) Swap((*a)[start], (*a)[left]);
                if ((*a)[right].key < (*a)[start].key) Swap((*a)[right], (*a)[start]);
                for (;;) {
                    do { ++left; } while ((*a)[left].key < (*a)[start].key);
                    do { --right; } while ((*a)[start].key < (*a)[right].key);
                    if (left > right) break;
                    Swap((*a)[left], (*a)[right]);
                }
                Swap((*a)[start], (*a)[right]);
                if (right - start > end - left) { top[0] = start; top[1] = right; start = left; }
                else { top[0] = left; top[1] = end; end = right; }
                top += 2;
                continue;
            }
            left = start + 1; right = start;
            for (; left < end; right = left, ++left) {
                Entry* data = a->data;
                Entry* p = data + right;
                while (p[1].key < p[0].key) {
                    Swap(p[1], p[0]);
                    if (right == start) break;
                    --right; data = a->data; p = data+right;
                }
            }
            if (top <= stack) break;
            top -= 2; end = top[1]; start = top[0];
        } while (true);
    }
}


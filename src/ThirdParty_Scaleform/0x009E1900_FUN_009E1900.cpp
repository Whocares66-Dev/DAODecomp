typedef bool (__cdecl *Compare)(int, int);
__forceinline void Swap(int &a, int &b) { int tmp = a; a = b; b = tmp; }
// Sorts an array using a supplied comparison function.
// FUNCTION: 0x009E1900
void FUN_009E1900(int **array, Compare compare, int end)
{
    int stack[80];
    int *top;
    int start;
    if (!end) end = (int)array[1];
    if (end < 2) return;
    top = stack;
    start = 0;
loop:
        if (end - start > 9) {
            int mid = (end - start) / 2 + start;
            Swap((*array)[start], (*array)[mid]);
            int left = start + 1;
            int right = end - 1;
            if (compare((*array)[right], (*array)[left])) { Swap((*array)[right], (*array)[left]); }
            if (compare((*array)[start], (*array)[left])) { Swap((*array)[start], (*array)[left]); }
            if (compare((*array)[right], (*array)[start])) { Swap((*array)[right], (*array)[start]); }
            for (;;) {
                do { ++left; } while (compare((*array)[left], (*array)[start]));
                do { --right; } while (compare((*array)[start], (*array)[right]));
                if (left > right) break;
                Swap((*array)[left], (*array)[right]);
            }
            Swap((*array)[start], (*array)[right]);
            if (right - start > end - left) { top[0] = start; top[1] = right; start = left; }
            else { top[0] = left; top[1] = end; end = right; }
            top += 2;
            goto loop;
        }
        int j = start;
        for (int i = start + 1; i < end; ++i) {
            while (compare((*array)[j + 1], (*array)[j])) {
                Swap((*array)[j + 1], (*array)[j]);
                if (j == start) break;
                --j;
            }
            j = i;
        }
        if (top <= stack) return;
        top -= 2; start = top[0]; end = top[1];
    goto loop;
}




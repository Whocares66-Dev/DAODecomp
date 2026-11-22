struct SortValue {
    float x, y;
};

template<class T> struct SortArray {
    unsigned size, unk4, unk8;
    T** pages;

    __forceinline T& operator[](unsigned i) {
        unsigned page = i >> 10;
        unsigned offset = i & 1023;
        return pages[page][offset];
    }

    __forceinline const T& operator[](unsigned i) const {
        return pages[i >> 10][i & 1023];
    }
};

struct SortLess {
    const SortArray<SortValue>* values;

    __forceinline bool operator()(unsigned a, unsigned b) const {
        return (*values)[a].y < (*values)[b].y;
    }
};

__forceinline void swapIndex(unsigned& a, unsigned& b) {
    unsigned tmp = a;
    a = b;
    b = tmp;
}

// Sorts the indices by ascending y coordinate, using insertion sort for ranges of nine or fewer.
// FUNCTION: 0x009E4ED0
void FUN_009E4ED0(SortArray<unsigned>& arr, SortLess less, int end)
{
    if (!end) end = arr.size;
    if (end < 2) return;
    const SortArray<unsigned>& indices = arr;
    int stack[80];
    int* sp = stack;
    int start = 0;
    for (;;) {
        int len = end - start;
        int i = start;
        int j;
        if (len > 9) {
            swapIndex(arr[i], arr[start + len / 2]);
            ++i;
            j = end - 1;
            if (less(indices[j], indices[i])) {
                swapIndex(arr[j], arr[i]);
            }
            if (less(indices[start], indices[i])) {
                swapIndex(arr[start], arr[i]);
            }
            if (less(indices[j], indices[start])) {
                swapIndex(arr[j], arr[start]);
            }
            for (;;) {
                do { ++i; } while (less(indices[i], indices[start]));
                do { --j; } while (less(indices[start], indices[j]));
                if (i > j) break;
                swapIndex(arr[i], arr[j]);
            }
            swapIndex(arr[start], arr[j]);
            if (j - start > end - i) {
                sp[0] = start;
                sp[1] = j;
                start = i;
            } else {
                sp[0] = i;
                sp[1] = end;
                end = j;
            }
            sp += 2;
        } else {
            j = start;
            i = j + 1;
            for (; i < end; j = i, ++i) {
                for (; less(indices[j + 1], indices[j]); --j) {
                    swapIndex(arr[j + 1], arr[j]);
                    if (j == start) break;
                }
            }
            if (sp <= stack) break;
            sp -= 2;
            end = sp[1];
            start = sp[0];
        }
    }
}

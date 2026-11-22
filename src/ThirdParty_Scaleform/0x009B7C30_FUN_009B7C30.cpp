struct GASValue;
struct GASEnvironment;
struct Entry;

class GMemory {
public:
    static void __stdcall Free(void* ptr) throw();
};

struct Collection {
    Entry* data;
    unsigned size;
    unsigned capacity;
    void FUN_009B6690(unsigned size) throw();

    ~Collection() throw() {
        FUN_009B6690(0);
        if (data)
            GMemory::Free(data);
    }
};

struct Context {
    void* unk0;
    void** unk4;
    GASEnvironment* unk8;
    int unkC;
    Collection fields;

    int FUN_009B7880(GASValue*, GASValue*) throw();
    __forceinline bool Less(GASValue* x, GASValue* y) { return FUN_009B7880(x, y) < 0; }
};

struct Array {
    GASValue** data;
    unsigned size;
};

static __forceinline void Swap(GASValue*& a, GASValue*& b) {
    GASValue* temp = a;
    a = b;
    b = temp;
}

// Sorts the array by the supplied fields, using insertion sort for small partitions.
// FUNCTION: 0x009B7C30
void FUN_009B7C30(Array* a, Context context, int end) {
    if (!end)
        end = a->size;
    if (end < 2)
        return;

    int stack[80];
    int* top = stack;
    int lo = 0;
    int left;
    for (;;) {
        left = lo;
        if (end - lo > 9) {
            int mid = (end - lo) / 2 + lo;
            Swap(a->data[left++], a->data[mid]);

            int right = end - 1;
            if (context.Less(a->data[right], a->data[left]))
                Swap(a->data[right], a->data[left]);
            if (context.Less(a->data[lo], a->data[left]))
                Swap(a->data[lo], a->data[left]);
            if (context.Less(a->data[right], a->data[lo]))
                Swap(a->data[right], a->data[lo]);

            for (;;) {
                do { ++left; } while (context.Less(a->data[left], a->data[lo]));
                do { --right; } while (context.Less(a->data[lo], a->data[right]));
                if (left > right)
                    break;
                Swap(a->data[left], a->data[right]);
            }
            Swap(a->data[lo], a->data[right]);

            if (right - lo > end - left) {
                top[0] = lo;
                top[1] = right;
                lo = left;
            } else {
                top[0] = left;
                top[1] = end;
                end = right;
            }
            top += 2;
            continue;
        }

        ++left;
        int j = lo;
        while (left < end) {
            while (context.Less(a->data[j + 1], a->data[j])) {
                Swap(a->data[j + 1], a->data[j]);
                if (j == lo)
                    break;
                --j;
            }
            j = left;
            ++left;
        }

        if (top <= stack)
            break;
        top -= 2;
        lo = top[0];
        end = top[1];
    }
}

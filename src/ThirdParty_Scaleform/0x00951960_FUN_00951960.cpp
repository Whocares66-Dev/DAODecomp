struct Object;

struct Ops {
    void (__fastcall *add)(Object*);
    void (__fastcall *release)(Object*, int);
};

struct Object {
    int unk0, unk4;
    Ops* unk8;
    int pad[29];
    int unk80;
};

struct Array {
    Object** data;
    int count;
};

void FUN_0094F180(Object** a, Object** b);

__forceinline void SwapReferences(Object** a, Object** b)
{
    if (*a)
        (*a)->unk8->add(*a);
    Object* saved = *a;

    if (*b)
        (*b)->unk8->add(*b);
    if (*a)
        (*a)->unk8->release(*a, 0);
    *a = *b;

    if (saved)
        saved->unk8->add(saved);
    if (*b)
        (*b)->unk8->release(*b, 0);
    *b = saved;

    if (saved)
        saved->unk8->release(saved, 0);
}

__forceinline bool KeyLess(Object* a, Object* b)
{
    int rightKey = b->unk80;
    return a->unk80 < rightKey;
}

// Sorts reference-counted objects by their signed key, using insertion sort for small partitions.
// FUNCTION: 0x00951960
void FUN_00951960(Array* array, int, int end)
{
    if (!end)
        end = array->count;
    if (end < 2)
        return;

    int pending[80];
    int* top = pending;
    int first = 0;
    int left, right;

    for (;;) {
        if (end - first > 9) {
            FUN_0094F180(&array->data[first], &array->data[first + (end - first) / 2]);

            left = first + 1;
            right = end - 1;
            if (KeyLess(array->data[right], array->data[left]))
                FUN_0094F180(&array->data[right], &array->data[left]);
            if (KeyLess(array->data[first], array->data[left]))
                FUN_0094F180(&array->data[first], &array->data[left]);
            if (array->data[right]->unk80 < array->data[first]->unk80)
                FUN_0094F180(&array->data[right], &array->data[first]);

            for (;;) {
                int pivotKey = array->data[first]->unk80;
                do { ++left; } while (array->data[left]->unk80 < pivotKey);
                do { --right; } while (pivotKey < array->data[right]->unk80);
                if (left > right)
                    break;
                SwapReferences(&array->data[left], &array->data[right]);
            }
            FUN_0094F180(&array->data[first], &array->data[right]);

            // Save the larger partition and sort the smaller one next.
            if (right - first > end - left) {
                top[0] = first;
                top[1] = right;
                first = left;
            } else {
                top[0] = left;
                top[1] = end;
                end = right;
            }
            top += 2;
            continue;
        }

        for (right = first, left = right++; right < end; left = right++) {
            while (KeyLess(array->data[left + 1], array->data[left])) {
                SwapReferences(&array->data[left + 1], &array->data[left]);
                if (left == first)
                    break;
                --left;
            }
        }

        if (top <= pending)
            return;
        top -= 2;
        first = top[0];
        end = top[1];
    }
}

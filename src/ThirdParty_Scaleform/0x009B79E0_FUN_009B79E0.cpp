struct GASValue;
struct Object;
struct State
{
    Object *unk0;
    Object *unk4;
    unsigned char unk8;
};
void __fastcall FUN_00980BF0(State *) throw();
struct Compare
{
    int unk0, unk4;
    State state;
    int unk14, unk18;
    int FUN_009B73F0(GASValue *, GASValue *);

    __forceinline bool Less(GASValue *a, GASValue *b)
    {
        return FUN_009B73F0(a, b) < 0;
    }
};
struct Array
{
    GASValue **data;
    unsigned size;
};

static __forceinline void Swap(GASValue *&a, GASValue *&b)
{
    GASValue *temp = a;
    a = b;
    b = temp;
}

// Sorts the array with the supplied comparator, using insertion sort for small
// partitions.
// FUNCTION: 0x009B79E0
void FUN_009B79E0(Array *a, Compare context, int end)
{
    if (!end)
        end = a->size;
    if (end < 2)
    {
        FUN_00980BF0(&context.state);
        return;
    }

    int stack[80];
    int *top = stack;
    int lo = 0;
    int left;
    for (;;)
    {
        left = lo;
        if (end - lo > 9)
        {
            int mid = (end - lo) / 2 + lo;
            Swap(a->data[left++], a->data[mid]);

            int right = end - 1;
            if (context.Less(a->data[right], a->data[left]))
                Swap(a->data[right], a->data[left]);
            if (context.Less(a->data[lo], a->data[left]))
                Swap(a->data[lo], a->data[left]);
            if (context.Less(a->data[right], a->data[lo]))
                Swap(a->data[right], a->data[lo]);

            for (;;)
            {
                do
                {
                    ++left;
                } while (context.Less(a->data[left], a->data[lo]));
                do
                {
                    --right;
                } while (context.Less(a->data[lo], a->data[right]));
                if (left > right)
                    break;
                Swap(a->data[left], a->data[right]);
            }
            Swap(a->data[lo], a->data[right]);

            if (right - lo > end - left)
            {
                top[0] = lo;
                top[1] = right;
                lo = left;
            }
            else
            {
                top[0] = left;
                top[1] = end;
                end = right;
            }
            top += 2;
            continue;
        }

        ++left;
        int j = lo;
        while (left < end)
        {
            while (context.Less(a->data[j + 1], a->data[j]))
            {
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
    FUN_00980BF0(&context.state);
}

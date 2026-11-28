struct GASObjectInterface;
struct GASEnvironment;

struct GASValue
{
    void *unk0;
    void *unk4;
    unsigned char unk8;
    void FUN_00980E00(const GASValue *, unsigned char);
};

struct Compare
{
    GASObjectInterface *object;
    unsigned flags;
    GASValue function;
    GASEnvironment *env;
    void *unk18;

    int FUN_009B73F0(GASValue *, GASValue *);
    __forceinline bool Less(GASValue *a, GASValue *b)
    {
        return FUN_009B73F0(a, b) < 0;
    }

    __forceinline Compare(const Compare &src) : object(src.object), flags(src.flags)
    {
        function.FUN_00980E00(&src.function, 0);
        env = src.env;
        unk18 = src.unk18;
    }
};

struct Array
{
    GASValue **data;
    unsigned count;
};

void __fastcall FUN_00980BF0(GASValue *) throw();

static __forceinline void Swap(GASValue *&a, GASValue *&b)
{
    GASValue *temp = a;
    a = b;
    b = temp;
}

// Sorts the array with the supplied comparator, using insertion sort for small
// partitions.
void FUN_009B79E0(Array *a, Compare context, int end)
{
    if (!end)
        end = a->count;
    if (end < 2)
    {
        FUN_00980BF0(&context.function);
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
    FUN_00980BF0(&context.function);
}

struct GASArrayObject
{
    int pad0[13];
    GASValue **values;
    unsigned size;
    void FUN_009B7E90(const Compare &cmp);
};

// Sorts a nonempty array with a copy of the supplied comparison context.
// FUNCTION: 0x009B7E90
void GASArrayObject::FUN_009B7E90(const Compare &cmp)
{
    if (size > 0)
    {
        Array range;
        range.data = values;
        range.count = size;
        FUN_009B79E0(&range, cmp, 0);
    }
}

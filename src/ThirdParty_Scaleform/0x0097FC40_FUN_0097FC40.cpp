unsigned FUN_0097B6A0(unsigned);
struct Data { unsigned mask, unk4, unk8, unkC; };
typedef struct {
public:
    void FUN_0097FB10(Data*, int);
    void FUN_0097FC40(Data*, int);
} UnknownObject;
// Calls the handler for each set bit in the mask.
// FUNCTION: 0x0097FC40
void UnknownObject::FUN_0097FC40(Data* data, int arg)
{
    unsigned count = (unsigned char)FUN_0097B6A0(data->mask);
    if (count == 1) {
        FUN_0097FB10(data, arg);
        return;
    }
    unsigned i = 0;
    unsigned bit = 1;
    while (i < count) {
        if (data->mask & bit) {
            ++i;
            Data copy = *data;
            copy.mask = bit;
            FUN_0097FB10(&copy, arg);
        }
        bit *= 2;
    }
}



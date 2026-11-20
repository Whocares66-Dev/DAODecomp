struct Result {
    unsigned char value;
    void FUN_00982B90(int);
};
struct Container {
    int pad0[33];
    int* unk84;
    int* unk88;
    int pad8C[2];
    int** unk94;
    unsigned unk98;
};
// Retrieves an element from a segmented collection or marks the result empty.
// FUNCTION: 0x00980FA0
Result* __fastcall FUN_00980FA0(Container* self, void*, Result* result, unsigned index) {
    if ((unsigned)((self->unk84 - self->unk88) + (self->unk98 - 1) * 32) < index) {
        result->value = 1;
        return result;
    }
    int* element = 0;
    unsigned size = (((volatile Container*)self)->unk84 - self->unk88) + (self->unk98 - 1) * 32;
    if (index <= size) {
        unsigned pos = size - index;
        element = &self->unk94[pos >> 5][pos & 31];
    }
    result->FUN_00982B90(*element);
    return result;
}


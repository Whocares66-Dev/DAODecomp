struct Level3 {
    int pad0[25];
    int value;
};

struct Level2 {
    int pad0[7];
    Level3* next;
};

struct Level1 {
    int pad0[4];
    Level2* next;
};

class GFxMovieDefImpl {
public:
    int pad0[7];
    Level1* field_0x1C;
    int vfunction15();
};

// FUNCTION: 0x009185F0
int GFxMovieDefImpl::vfunction15() {
    return field_0x1C->next->next->value;
}

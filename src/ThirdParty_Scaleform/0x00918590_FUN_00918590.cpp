// Candidate for 0x00918590 FUN_00918590. Check: python tools/daocheck.py <this file>

struct Node3 {
    char pad0[0x20];
    int value20;
};

struct Node2 {
    char pad0[0x1C];
    Node3* n1C;
};

struct Node1 {
    char pad0[0x10];
    Node2* n10;
};

class GFxMovieDefImpl {
public:
    char pad0[0x1C];
    Node1* field1C;
    int FUN_00918590();
};

// FUNCTION: 0x00918590
int GFxMovieDefImpl::FUN_00918590()
{
    return field1C->n10->n1C->value20 + 0xc;
}

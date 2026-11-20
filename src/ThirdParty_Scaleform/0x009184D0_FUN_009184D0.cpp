struct Node;
struct GFxMovieDefImpl {
    char pad0[0x1c];
    Node* unk1C;
    float vfunction9();
};
struct Node {
    char pad0[0x10];
    struct Inner* unk10;
};
struct Inner {
    char pad0[0x1c];
    struct Value* unk1C;
};
struct Value {
    char pad0[0x3c];
    float unk3C;
};
// FUNCTION: 0x009184D0
float GFxMovieDefImpl::vfunction9() {
    return unk1C->unk10->unk1C->unk3C;
}

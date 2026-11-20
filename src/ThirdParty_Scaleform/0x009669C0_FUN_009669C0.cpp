struct Inner { void FUN_009DB820(); };
struct Outer {
    char pad[0x1b4];
    Inner* inner;
    void FUN_0097B310();
    void FUN_00964E90();
    void FUN_009669C0();
};
// FUNCTION: 0x009669C0
void Outer::FUN_009669C0() {
    if (inner != 0) inner->FUN_009DB820();
    FUN_0097B310();
    FUN_00964E90();
}

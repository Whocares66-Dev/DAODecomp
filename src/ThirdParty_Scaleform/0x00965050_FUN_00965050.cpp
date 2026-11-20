struct InnerCall { void FUN_009dad90(int* data); };
struct Outer {
    char pad[0xa4];
    InnerCall call;
    void FUN_00964e90();
    void FUN_00965050(int* data);
};
// FUNCTION: 0x00965050
void Outer::FUN_00965050(int* data) {
    call.FUN_009dad90(data);
    FUN_00964e90();
}

struct Wrapper {
    void FUN_00949740(int, int, int, int, int, int, int);
    void FUN_0094C350(int a, int b, int c, int d, int e);
};

// Forwards parameters to FUN_00949740 with two null output arguments.
// FUNCTION: 0x0094C350
void Wrapper::FUN_0094C350(int a, int b, int c, int d, int e) {
    FUN_00949740(a, b, c, d, 0, 0, e);
}

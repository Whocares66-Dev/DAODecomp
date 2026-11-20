struct Buffer356 {
    int data[89];
    void FUN_0097A130(int, int, int, int, int, int);
    void FUN_0097AB80(int*);
    void FUN_0097A200();
};

// FUNCTION: 0x0097ACF0
void FUN_0097ACF0(int a, int* b, int c, int d, int e, int f, int g)
{
    Buffer356 local;
    if (a && c) {
        local.FUN_0097A130(a, c, d, e, f, g);
        local.FUN_0097AB80(b);
        local.FUN_0097A200();
    }
}


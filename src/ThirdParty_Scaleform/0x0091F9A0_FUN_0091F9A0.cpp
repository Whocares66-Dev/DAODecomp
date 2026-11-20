struct RefThing { unsigned char state; int* ptr; void f(int**); };
void FUN_00983360();
// FUNCTION: 0x0091F9A0
void RefThing::f(int** p) {
    if (state >= 5) FUN_00983360();
    state = 5;
    int* q = *p;
    ptr = q;
    ++q[3];
}

void __fastcall FUN_00924950(int* p);
volatile void* __fastcall FUN_00992100(volatile int* p);

// Initializes a collection of state and embedded objects.
// FUNCTION: 0x009946C0
int* __fastcall FUN_009946C0(int* p, void*, int a, int b)
{
    p[0] = a;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    FUN_00992100(p + 4);
    *(volatile int*)&p[47] = 0;
    *(volatile int*)&p[48] = (int)(p + 47);
    *(volatile int*)&p[51] = 0;
    *(volatile int*)&p[50] = 0;
    *(volatile int*)&p[49] = 0;
    int* q = (int*)*(volatile int*)&p[51];
    if (q)
        FUN_00924950(q);
    p[51] = 0;
    FUN_00992100(p + 52);
    FUN_00992100(p + 95);
    FUN_00992100(p + 138);
    *(volatile int*)&p[320] = 0;
    *(volatile float*)&p[589] = 0.0;
    *(volatile int*)&p[587] = 0;
    *(volatile float*)&p[588] = 0.0;
    *((char*)p + 0x948) = 0;
    *((char*)p + 0x949) = 0;
    p[590] = b;
    return p;
}



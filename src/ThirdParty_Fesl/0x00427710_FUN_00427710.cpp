#include <stdio.h>

struct FeslLogger {
    virtual ~FeslLogger() {}
    virtual unsigned char vf1(int a, int b, int c);
    virtual void vf2(int a);
    virtual void vf3(int a);
    virtual void vf4(int a);
    virtual void vf5(int a);
    virtual void vf6(int a, const char* b, int c, int d, int e);
};
extern FeslLogger* g_feslLogger;

struct FeslStatic {
    virtual ~FeslStatic() {}
};
static __forceinline FeslStatic* GetStatic() {
    static FeslStatic s;
    return &s;
}

struct FeslSink {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual int vf4(char* buf);
};

// Formats a "verify ... failed" message and logs it.
// FUNCTION: 0x00427710
struct FeslVerify : FeslSink {
    int FUN_00427710(int file, int line, int expr);
};
int FeslVerify::FUN_00427710(int p1, int p2, int p3) {
    int buf[96];
    sprintf((char*)buf, "verify '%.128s' at %.128s:%ld failed\n", p1, p2, p3);
    GetStatic();
    if (g_feslLogger->vf1(6, 0, 0)) {
        GetStatic();
        g_feslLogger->vf6(p3, "", p2, p1, p1);
    }
    vf4((char*)buf);
    return 0;
}

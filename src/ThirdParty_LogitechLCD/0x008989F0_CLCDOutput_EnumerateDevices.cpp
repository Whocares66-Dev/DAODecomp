#include <string.h>
struct lgLcdConnectContextW { char pad[0x14]; int connection; };
struct LCDOpen { int connection, index, callback, context, device; };
unsigned long __stdcall lgLcdConnectW(lgLcdConnectContextW*);
unsigned long __stdcall FUN_00908FF7(int,int,int);
int __stdcall FUN_00909010(int,int,int);
unsigned long __stdcall FUN_00909029(int);
unsigned long __stdcall lgLcdClose(int);
unsigned long __stdcall lgLcdSetAsLCDForegroundApp(int,int);
class CLCDOutput {
public:    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void OnClosingDevice(int);
    virtual void OnDisconnecting(int);
    char pad4[0x80];
    int connection, device;
    char pad8c[0xc];
    int unk98, unk9c;
    lgLcdConnectContextW context;
    char padb8[0x10];
    int unkc8, unkcc;
    void EnumerateDevices();
    __forceinline void SetAsForeground(int foreground) { unk9c = foreground; if (device != -1) lgLcdSetAsLCDForegroundApp(device, foreground); }
};
// FUNCTION: 0x008989F0
void CLCDOutput::EnumerateDevices() {
    char desc[0x224];
    if (connection == -1) {
        if (lgLcdConnectW(&context)) return;
        connection = context.connection;
        device = -1;
    }
    if (device != -1) { lgLcdClose(device); device = -1; }
    FUN_00908FF7(connection, unkc8, unkcc);
    memset(desc, 0, sizeof(desc));
    int result = FUN_00909010(connection, 0, (int)desc);
    if (result != 0) {
        if (result != 0x103) { OnClosingDevice(device); OnDisconnecting(connection); }
        return;
    }
    {
        LCDOpen open;
        memset(&open, 0, sizeof(open));
        open.connection = connection;
        open.index = 0;
        if (FUN_00909029((int)&open) == 0) {
            device = open.device;
            unk98 = 0;
            SetAsForeground(unk9c);
        }
    }
}


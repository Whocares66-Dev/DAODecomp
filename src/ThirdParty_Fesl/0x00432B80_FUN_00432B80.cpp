#include <string.h>
struct Data { int pad[40]; char text[128]; };
struct Holder { int pad[3]; Data* data; };
struct Client {
    virtual void vf0();
    virtual void Send(int, void*);
    int pad[30]; Holder* holder;
};
struct Request { int a, b, c, d; char e; };
struct FeslContext {
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0c();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1c();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2c();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3c();
    virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4c();
    Client* client; int pad[4]; char flag18, flag19; char pad1a[2]; int value;
    void FUN_00432B80();
};
// Clears a pending text field or sends a request based on the pending flags.
// FUNCTION: 0x00432B80
void FeslContext::FUN_00432B80() {
    if (flag18) {
        strncpy(client->holder->data->text, "", 128);
        flag18 = 0;
        vf4c();
    } else if (flag19) {
        Request r;
        r.d = value;
        r.a = 0; r.b = 0; r.c = 0; r.e = 1;
        client->Send(0x12, &r);
    } else {
        client->Send(7, 0);
    }
}

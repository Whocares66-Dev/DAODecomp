struct Inner { int pad[4]; int mode; };
struct Mid { int pad[2]; int state; };

struct FeslObj {
    virtual void vf0();
    virtual void Notify(int code, int arg);
    char pad[0x20];
    Mid* mid;
    char pad2[0x54];
    Inner* inner;
    void Run();
};

// Dispatches a notification (0x10 or 0x12) if the state is in a fixed list.
// FUNCTION: 0x00431AB0
void FeslObj::Run()
{
    int list[10] = { 7, 8, 9, 10, 11, 12, 13, 14, 15, -1 };
    for (int i = 0; list[i] != -1; i++) {
        if (mid->state == list[i]) {
            if (inner->mode == 1) {
                Notify(0x10, 0);
                return;
            }
            Notify(0x12, 0);
            return;
        }
    }
}

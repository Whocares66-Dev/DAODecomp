// Candidate for 0x004591C0 Renderer::SetLowEndHardwareMode.

class ClientOptionsSub {
public:
    virtual void slot0();  virtual void slot1();  virtual void slot2();  virtual void slot3();
    virtual void slot4();  virtual void slot5();  virtual void slot6();  virtual void slot7();
    virtual void slot8();  virtual void slot9();  virtual void slot10(); virtual void slot11();
    virtual void slot12(); virtual void slot13(); virtual void slot14(); virtual void slot15();
    virtual void slot16(); virtual void slot17(); virtual void slot18(); virtual void slot19();
    virtual void slot20(); virtual void slot21(int value);
};

class CClientOptions {
public:
    char pad0[0x4F0];
    ClientOptionsSub sub4F0;   // 0x4F0
    char pad1[0x500 - 0x4F0 - 4];
    ClientOptionsSub sub500;   // 0x500
};

extern CClientOptions* g_ClientOptions;
extern unsigned char g_lowEndHardwareMode;

void SetGraphicsDetailLevel(int level);

class Renderer {
public:
    static void SetLowEndHardwareMode(bool low_end);
};

// FUNCTION: 0x004591C0
void Renderer::SetLowEndHardwareMode(bool low_end)
{
    CClientOptions* opts = g_ClientOptions;
    g_lowEndHardwareMode = low_end;
    if (low_end) {
        SetGraphicsDetailLevel(0);
        if (opts != 0) {
            opts->sub4F0.slot21(0);
            opts->sub500.slot21(1);
            return;
        }
    }
    else if (opts != 0) {
        opts->sub500.slot21(0);
    }
}

namespace Input { class StateAnswer { public: void SetBool(bool value); void SetInt(int value); }; }
class InputWord { public: unsigned int GetCode(); unsigned int GetModifiers(); };
class Stub { public: char GetByte_0xC(); };
struct CClientOptions { char pad[0x350]; Stub opt; };
extern CClientOptions* g_ClientOptions;

namespace ECInput {
class RawInputWin32 {
public:
    unsigned int GetModifierMask();
    void QueryMouseState(unsigned int* word, void* out);
    char pad0[0x14];
    int mouseX;
    int mouseY;
    char pad1[0x179 - 0x1c];
    bool mouseOk;
    char pad2[0x188 - 0x17a];
    unsigned char b[8];
};
}

#define BTN(n) \
    if ((b[n] & 0x80) && w->GetModifiers() == mask) a->SetBool(true); \
    else a->SetBool(false);

// FUNCTION: 0x0087E0E0
void ECInput::RawInputWin32::QueryMouseState(unsigned int* word, void* out)
{
    if (!mouseOk) return;
    InputWord* w = (InputWord*)word;
    Input::StateAnswer* a = (Input::StateAnswer*)out;
    unsigned int mask = GetModifierMask();
    if (w->GetCode() == 0x14) {
        a->SetInt(mouseX);
    } else if (w->GetCode() == 0x15) {
        a->SetInt(mouseY);
    }
    unsigned int c1 = w->GetCode();
    if (c1 == (g_ClientOptions->opt.GetByte_0xC() != 0) + 0xc) {
        BTN(0)
    }
    unsigned int c2 = w->GetCode();
    if (c2 == (g_ClientOptions->opt.GetByte_0xC() ? 0xc : 0xd)) {
        BTN(1)
    }
    if (w->GetCode() == 0xe) { BTN(2) }
    if (w->GetCode() == 0xf) { BTN(3) }
    if (w->GetCode() == 0x10) { BTN(4) }
    if (w->GetCode() == 0x11) { BTN(5) }
    if (w->GetCode() == 0x12) { BTN(6) }
    if (w->GetCode() == 0x13) { BTN(7) }
}

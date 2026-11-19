// Candidate for 0x007A6C10 CSSubActionHandler::PlayClipWithPlacement.

__declspec(align(16)) struct ClipPlacement {
    unsigned char b00;
    unsigned char b01;
    unsigned short pad02;
    int i04;
    int i08;
    int i0c;
    float f10;
    float f14;
    float f18;
    int i1c;
    float f20;
    float f24;
    unsigned char b28;
};

class CSSubActionHandler {
public:
    static void __cdecl ComputeClipPlacement(void *actor, void *clipRequest, ClipPlacement *outPlacement);
    static void __cdecl PlayClipTimed(CSSubActionHandler *self, int p2, int value, void *out);
    static void __cdecl PlayClipWithPlacement(CSSubActionHandler *self, int value, bool flag, void *clipRequest);
};

// FUNCTION: 0x007A6C10
void __cdecl CSSubActionHandler::PlayClipWithPlacement(CSSubActionHandler *self, int value, bool flag, void *clipRequest)
{
    if (flag) {
        ClipPlacement cp;
        cp.f10 = 0.0f;
        cp.f14 = 0.0f;
        cp.f18 = 0.0f;
        cp.f20 = 0.0f;
        cp.f24 = 1.0f;
        cp.b00 = 0;
        cp.b01 = 0;
        cp.b28 = 0;
        ComputeClipPlacement(self, clipRequest, &cp);
        PlayClipTimed(self, 0, value, &cp);
        return;
    }
    void **vt = *(void ***)self;
    ((void (__thiscall *)(void *, int, float, float, int))vt[0x2c])(self, value, 1.0f, -2.0f, 1);
}

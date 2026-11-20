class CDataArrays {
public:
    int GetFlag(unsigned int index);
    void SetFlag(unsigned int index, int value);
};

struct SubAction {
    int pad0[3];
    int f0c;
    int pad10;
    int f14;
    int pad18;
    CDataArrays *arrays;
};

inline bool IsClipDone(SubAction *sa) {
    return (sa->f14 - sa->f0c) <= 0;
}

struct ClipRequest {
    float f00;
    float f04;
    float f08;
    int pad0c;
    float f10;
    float f14;
    unsigned char b18;
    unsigned char p19;
    unsigned char p1a;
    unsigned char p1b;
    int u1c;
    int a20;
    unsigned char b24;
    unsigned char p25;
    unsigned char p26;
    unsigned char p27;
    int c28;
    int d2c;
    unsigned char e30;
    unsigned char p31;
    unsigned char p32;
    unsigned char p33;
    float f34;
    float f38;
    int pad3c;
    float f40;
    float f44;
    float f48;
    int pad4c;
    unsigned char b50;
    unsigned char b51;
    unsigned char p52;
    unsigned char p53;
    int i54;
    float f58;
};

class CSSubActionHandler {
public:
    static void __cdecl ComputeClipPlacement(void *actor, void *clipRequest, unsigned char *outPlacement);
    static void __cdecl PlayClipTimed(void *creature, int p2, unsigned int value, void *out);
    static int __stdcall PlayClipOnce(void *subAction, void *creature, int value, int p4,
                                      unsigned char p5, unsigned char p6, unsigned char p7);
};

// FUNCTION: 0x007A5E80
int __stdcall CSSubActionHandler::PlayClipOnce(void *subAction, void *creature, int value, int p4,
                                               unsigned char p5, unsigned char p6, unsigned char p7)
{
    SubAction *sa = (SubAction *)subAction;
    CDataArrays *arrays = sa->arrays;
    int result = 0;
    if (arrays != 0) {
        if (arrays->GetFlag(0) == 0) {
            arrays->SetFlag(0, 1);
            __declspec(align(16)) int placement[4];
            ClipRequest req;
            unsigned char *pb = (unsigned char *)placement;
            req.f34 = 0.0f;
            req.f38 = 0.0f;
            req.f40 = 0.0f;
            req.f44 = 0.0f;
            req.f48 = 0.0f;
            req.f58 = 0.0f;
            req.b24 = p5;
            req.f00 = 0.0f;
            req.a20 = p4;
            req.f04 = 0.0f;
            req.f08 = 0.0f;
            req.f10 = 0.0f;
            req.f14 = 1.0f;
            req.c28 = 0;
            req.d2c = 0;
            req.b50 = 0;
            req.b51 = 0;
            req.i54 = 0;
            req.e30 = p6;
            pb[0] = 0;
            pb[1] = 0;
            req.b18 = 0;
            CSSubActionHandler::ComputeClipPlacement(creature, &req.a20, pb);
            req.b18 = p7;
            CSSubActionHandler::PlayClipTimed(creature, (int)subAction, value, placement);
        }
        if (sa->f14 - sa->f0c <= 0) {
            result = 1;
        }
    } else {
        result = -3;
    }
    return result;
}

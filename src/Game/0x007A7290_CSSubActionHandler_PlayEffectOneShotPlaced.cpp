// Candidate for 0x007A7290 CSSubActionHandler::PlayEffectOneShotPlaced.

class Stub {
public:
    int GetDword_0x34();
};

__declspec(align(16)) struct EffectBuf {
    unsigned char a;
    unsigned char b;
    unsigned short pad2;
    float fl[9];
    unsigned char c;
};

class CSSubActionHandler {
public:
    int pad0;
    static void __cdecl SyncEffectPlacement(CSSubActionHandler* self, Stub* p3, EffectBuf* out);
    static void __cdecl PlayClipTimed(CSSubActionHandler* self, int p2, int value, EffectBuf* out);
    static void __cdecl PlayEffectOneShotPlaced(CSSubActionHandler* self, int p2, Stub* p3);
};

// FUNCTION: 0x007A7290
void __cdecl CSSubActionHandler::PlayEffectOneShotPlaced(CSSubActionHandler* self, int p2, Stub* p3)
{
    EffectBuf buf;
    buf.fl[3] = 0.0f;
    buf.fl[4] = 0.0f;
    buf.fl[5] = 0.0f;
    buf.fl[7] = 0.0f;
    buf.fl[8] = 1.0f;
    buf.a = 0;
    buf.b = 0;
    buf.c = 0;
    SyncEffectPlacement(self, p3, &buf);
    PlayClipTimed(self, p2, p3->GetDword_0x34(), &buf);
}


// best attempt, score 25 (0 = match), GPT-6.1 Terra (Codex): Best score 25, first difference +0xba; fail block at +0x114 is emitted after LockIndices instead of before it, changing branches at +0xb9 and +0xf2. Volatile read matches multiplication order; explicit labels, separate failure returns, condition inversions and nested index lock branches did not yield original block placement. Suspect source control flow or compiler block ordering.
#include <string.h>

namespace Renderer {
class GDynamicVertexStream {
public:
    int unk00;
    int unk04;
    int unk08;
    void* unk0C;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    int unk20;
    int unk24;
    int unk28;
    int unk2C;
    int unk30;
    char pad0[0x78 - 0x34];
    int unk78;
    int unk7C;
    int unk80;
    int unk84;
    unsigned char unk88;
    unsigned char unk89;
    int unk8C;
    int unk90;
    int unk94;
    int unk98;
    int unk9C;
    int unkA0;
    int unkA4;
    int unkA8;
    int unkAC;
    int unkB0;
    void* LockVertices(int count, int stride);
    void UnlockVertices();
    void* LockIndices(int count);
    void UnlockIndices();
    bool PrepareIndexedPrimitive(void* drawParams);
};
}

extern unsigned char DAT_00c4bde4;

// FUNCTION: 0x00A26A70
bool Renderer::GDynamicVertexStream::PrepareIndexedPrimitive(void* drawParams)
{
    const int* dp = (const int*)drawParams;
    unk98 = dp[0];
    unk9C = dp[1];
    unkA0 = dp[2];
    unkA4 = dp[3];
    unkA8 = dp[4];
    if (DAT_00c4bde4 != 0 && unk2C != 0 && unk30 != 0) {
        return true;
    }
    unsigned count = (unsigned)unk18;
    if (count < 0x20) {
        unkAC = 3;
        unkB0 = (int)((unsigned)unk78 / (unsigned)(unk14 * 3));
        return true;
    }
    if (unk88 == 0) {
        int stride = unk14;
        unsigned uVar1 = (unsigned)unk78;
        if ((unsigned)(stride * count) > uVar1) {
            unkAC = 3;
            unkB0 = (int)(uVar1 / (unsigned)(stride * 3));
            return true;
        }
        void* p = LockVertices(unk18, stride);
        if (p) {
        memcpy(p, (void*)unk08, *(volatile int*)&unk18 * unk14);
        UnlockVertices();
        unk88 = 1;
        } else {
    unkAC = 0;
    return false;
        }
    }
    if (unk89 == 0) {
        if ((unsigned)(unk1C * 2) > (unsigned)unk7C) {
            unkB0 = (int)((unsigned)unk7C / 6u);
            unkAC = 2;
            return true;
        }
        void* p = LockIndices(unk1C);
        if (p == 0) goto fail;
        memcpy(p, unk0C, unk1C * 2);
        UnlockIndices();
        unk89 = 1;
    }
    unkAC = 1;
    return true;
fail:
    unkAC = 0;
    return false;
}

namespace Renderer {

void __cdecl BindMainRenderTarget(unsigned char flag);

class ShadowMaps {
public:
    static void StopPartition();
    void RestoreTarget();

    static int s_flags;
    static int s_currentPartitionIndex;
    static int s_nearPartitionIndex;
    static int s_farPartitionIndex;
    static int s_partitions;
    static int s_shaderBuffer[0x24];
};

}

extern int DAT_00c1e790[0x10];
extern float DAT_00c1e7cc;
extern int DAT_00c1e7d0;
extern int DAT_00c1e7d4;
extern int DAT_00c1e7d8;
extern int DAT_00c1e7dc;
extern unsigned char g_shadowPartitionActive;

struct Mat16 {
    int v[16];
};

namespace Renderer {

// FUNCTION: 0x00452D40
void ShadowMaps::StopPartition()
{
    if ((s_flags & 3) != 0 && s_currentPartitionIndex != -1) {
        char* cur = (char*)(s_currentPartitionIndex * 0x6d0 + s_partitions);
        ((ShadowMaps*)cur)->RestoreTarget();
        s_flags = s_flags & 0xfffffff7;
        char* nearP = (char*)(s_nearPartitionIndex * 0x6d0 + s_partitions);
        s_currentPartitionIndex = -1;
        *(Mat16*)s_shaderBuffer = *(Mat16*)(nearP + 0x80);
        DAT_00c1e7d0 = *(int*)(nearP + 0x160);
        DAT_00c1e7d4 = *(int*)(nearP + 0x164);
        DAT_00c1e7d8 = *(int*)(nearP + 0x168);
        int near16c = *(int*)(nearP + 0x16c);
        char* farP = (char*)(s_farPartitionIndex * 0x6d0 + s_partitions + 0x80);
        DAT_00c1e7dc = near16c;
        *(Mat16*)DAT_00c1e790 = *(Mat16*)farP;
        DAT_00c1e7cc = *(float*)((char*)s_partitions + 0xc4) - *(float*)((char*)s_partitions + 0x794);
        g_shadowPartitionActive = 0;
    }
}

}

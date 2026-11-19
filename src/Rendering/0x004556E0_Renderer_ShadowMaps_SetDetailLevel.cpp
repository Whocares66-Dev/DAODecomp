namespace Renderer {

class ShadowMaps {
public:
    static void SetDetailLevel(int level);
    static void Create();
    static void Shutdown();
    static void ResetMatrices();

    static int s_flags;
    static int s_detailLevel;
    static float* s_partitionDescriptions;
    static float s_farReachSquared;
};

// FUNCTION: 0x004556E0
void Renderer::ShadowMaps::SetDetailLevel(int level)
{
    if (s_flags & 1) {
        int prev = s_detailLevel;
        if (level == prev) {
            return;
        }
        s_detailLevel = level;
        switch (level) {
        case 1:
        case 2:
            if (prev == 1 || prev == 2) {
                break;
            }
            /* fall through */
        case 0:
        case 3:
            Shutdown();
            Create();
            break;
        default:
            break;
        }
        if (s_partitionDescriptions == 0) {
            return;
        }
        float arr[8];
        arr[0] = 0.0f;
        arr[1] = 5.0f;
        arr[2] = 7.0f;
        arr[3] = 10.0f;
        arr[4] = 0.0f;
        arr[5] = 15.0f;
        arr[6] = 20.0f;
        arr[7] = 30.0f;
        *s_partitionDescriptions = arr[level];
        float reach = arr[level + 4];
        s_partitionDescriptions[3] = reach;
        s_farReachSquared = reach * reach;
        ResetMatrices();
    } else {
        s_detailLevel = level;
    }
}

}

// Candidate for 0x0044C100 DirtySDK::NetIdleDel. Check: python tools/daocheck.py <this file>

namespace DirtySDK {
struct NetIdleEntry { int proc; int ref; };
extern NetIdleEntry g_netIdleProcs[];
extern int g_netIdleProcCount;

// Clears the idle entry equal to (proc, ref); NetIdleCall closes the gap.
// FUNCTION: 0x0044C100
void NetIdleDel(int proc, int ref) {
    if (proc != 0) {
        int i = 0;
        if (0 < g_netIdleProcCount) {
            do {
                if (g_netIdleProcs[i].proc == proc && g_netIdleProcs[i].ref == ref) {
                    g_netIdleProcs[i].proc = 0;
                    g_netIdleProcs[i].ref = 0;
                    return;
                }
                i++;
            } while (i < g_netIdleProcCount);
        }
    }
}
}

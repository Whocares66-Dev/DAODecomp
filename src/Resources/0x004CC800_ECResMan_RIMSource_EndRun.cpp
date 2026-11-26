// Candidate for 0x004CC800 ECResMan::RIMSource::EndRun.

#include "ECResMan/ResourceSource.h"  // verified class header (tools/adopt.py)
#include "ECResMan/ResMan.h"
namespace ECResMan {

struct RIMSource : ResourceSource {
    int GetLoadPhase();
    void EndRun();
};
ResMan* Manager();
}

// FUNCTION: 0x004CC800
void ECResMan::RIMSource::EndRun()
{
    ResourceSource::RemoveReference();
    if (GetLoadPhase() == 3) {
        void* p = &name;
        ECResMan::Manager()->ReleaseSource(p);
    }
}

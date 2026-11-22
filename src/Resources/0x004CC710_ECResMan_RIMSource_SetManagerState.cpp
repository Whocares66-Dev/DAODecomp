#include "ECResMan/ResourceSource.h"  // verified class header (tools/adopt.py)
namespace std {

}

namespace ECResMan {
struct ResMan {
    void SetRimState(std::wstring* name, int state);
};

ResMan* Manager();



struct RIMSource : ResourceSource {
    void SetManagerState(int status);
};
}

// FUNCTION: 0x004CC710
void ECResMan::RIMSource::SetManagerState(int status)
{
    std::wstring name = GetFileName();
    Manager()->SetRimState(&name, status);
}

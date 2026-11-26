#include "ECBase/ECString.h"
#include "ECResMan/ResMan.h"

// Keep the pool-string signatures local until the shared ResourceSource header is migrated.
namespace ECResMan {
class ResourceSource {
public:
    ECBase::ECString GetFileName();
};



ResMan* Manager();

struct RIMSource : ResourceSource {
    void SetManagerState(int status);
};
}

// FUNCTION: 0x004CC710
void ECResMan::RIMSource::SetManagerState(int status)
{
    ECBase::ECString name = GetFileName();
    Manager()->SetRimState(&name, status);
}

// Candidate for 0x0067C0D0 CCArea::RestoreStateOnObjects
#include "CCArea.h"
#include "CCObject.h"
#include "CClientExoApp.h"

// FUNCTION: 0x0067C0D0
void CCArea::RestoreStateOnObjects()
{
    for (unsigned int i = 0; i < objectIds.size(); ++i) {
        const ECBase::ECDynArray<unsigned int>& ids = objectIds;
        g_clientExoApp->GetObjectById(ids[i])->RestoreState();
    }
}

#include "CCObject.h"
// Candidate for 0x0074E6A0 CCObject::SetPlotGiver.

namespace SmartData {
}

class Journal {
public:
    void AddPlotGiver(unsigned int objectId);
    void RemovePlotGiver(int objectId);
};

class CClientExoApp {
public:
    Journal* GetJournal();
};

extern CClientExoApp* g_clientExoApp;


// FUNCTION: 0x0074E6A0
void CCObject::SetPlotGiver(bool flag)
{
    if (flag != isPlotGiver) {
        isPlotGiver = flag;
        Journal* journal = g_clientExoApp->GetJournal();
        if (journal != 0) {
            unsigned int id = CGameObject_data.Get();
            if (flag) {
                journal->AddPlotGiver(id);
                UpdatePlotMarker();
                return;
            }
            journal->RemovePlotGiver(id);
        }
        UpdatePlotMarker();
    }
}

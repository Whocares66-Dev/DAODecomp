#include "CClientExoApp.h"
#include "CCParty.h"
#include "PlotManager.h"
#include "ChanterBoard.h"
#include "ChanterEntry.h"
#include "LocString.h"

// FUNCTION: 0x006F3070
ChanterBoard::ChanterBoard()
    : chanterEntries(ECBase::ECDynArray<ChanterEntry *>(0)), header(LocString()), texture(ECBase::ECString())
{
    AddNamedMember(L"ChanterEntries", &chanterEntries);
    AddNamedMember(L"Header", &header);
    AddNamedMember(L"Texture", &texture);
}

// FUNCTION: 0x006F32D0 ChanterBoard::~ChanterBoard
void EmitChanterBoardDestructor(ChanterBoard *object)
{
    object->ChanterBoard::~ChanterBoard();
}

// FUNCTION: 0x006F3370
void ChanterBoard::AddEntry(void *plotRef, int visibleFlag, int acceptedFlag, bool accepted)
{
    ECBase::ECString guid;
    PlotManager *pm = g_clientExoApp->GetParty()->plotManager;
    if (pm != 0)
    {
        if (pm->GetPlotGuidByResRef(plotRef, &guid))
        {
            if (pm->GetPlotFlag(&guid, visibleFlag, 0, -1))
            {
                ChanterEntry *entry = new ChanterEntry();
                entry->name.Set(pm->GetPlotName(&guid));
                entry->journalText.Set(pm->GetFlagJournalText(&guid, visibleFlag));
                entry->plotRef.Set(*static_cast<const ECBase::ECString *>(plotRef));
                entry->accepted.Set(accepted);
                entry->acceptFlag = acceptedFlag;
                ECBase::ECDynArray<ChanterEntry *> *entries = chanterEntries.GetValueAddress();
                entries->push_back(entry);
                chanterEntries.NotifyObservers();
            }
        }
    }
}

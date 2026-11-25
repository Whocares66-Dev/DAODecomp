#include "ECBase/ECDynArray.h"
#include "PartyTacticEntry.h"
#include "AIMaster.h"
#include "CClientExoApp.h"
#include "CScriptEvent.h"
#include "PartyTactics.h"
#include "SmartData/Attribute.h"
#include "dao_vc8_intrin.h"
#pragma intrinsic(_ReadBarrier)

#include "SmartData/IAttribute.h"





class PartyTacticEntry;

namespace std {
template<> vector<PartyTacticEntry*>::size_type vector<PartyTacticEntry*>::size() const;
}


namespace ECBase {
// the exe tests the extent again after the loop condition's own test (a re-read the compiler does not merge)
template<> __forceinline SmartData::Attribute<int>& ECDynArray<SmartData::Attribute<int> >::operator[](unsigned int i) {
    SmartData::Attribute<int>* first = this->_Myfirst;
    _ReadBarrier();
    if (i < (first ? (unsigned)(this->_Mylast - first) : 0))
        return first[i];
    return s_default;
}
}

class CScriptEvent;


extern CClientExoApp* g_clientExoApp;

#include "CDataArrays.h"




// FUNCTION: 0x007ADB40
void PartyTactics::SetPresetId(int presetId)
{
    int presetIndexFound = 0;
    ECBase::ECDynArray<SmartData::Attribute<int> >* ids =
        presetIdList.GetValueAddress();
    for (;;) {
        if ((unsigned int)presetIndexFound >= ids->InlineSize()) {
            presetIndexFound = -1;
            break;
        }
        if ((*ids)[presetIndexFound].Get() == presetId) {
            break;
        }
        ++presetIndexFound;
    }
    if (presetIndexFound < 0) {
        return;
    }

    ECBase::ECDynArray<PartyTacticEntry*>* entries =
        tacticsList.GetValueAddress();
    for (unsigned int j = 0; j < entries->std::vector<PartyTacticEntry*>::size(); ++j) {
        (*entries)[j]->Reset();
    }

    CScriptEvent* ev = new CScriptEvent();
    ev->creator = ownerId;
    ev->SetObject(0, ownerId);
    ev->SetInteger(0, presetId);
    ev->type = 0x53;
    g_clientExoApp->aiMaster->DeliverNow(ownerId, ownerId, 10, ev);

    *presetIndex.GetValueAddress() = presetIndexFound;
    *presetType.GetValueAddress() = 2;
    presetType.NotifyObservers();
    presetIndex.NotifyObservers();
    tacticsList.NotifyObservers();
}

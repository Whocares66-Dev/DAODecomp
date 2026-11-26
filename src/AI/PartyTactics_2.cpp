#include "PartyTacticEntry.h"
#include "ECBase/ECDynArray.h"
#include "PartyTactics.h"
#include "Gff4/BlockRef.h"
#include "SmartData/Attribute.h"
#include "CCModule.h"
#include "CClientExoApp.h"
#include <vector>
#include "VC8VectorAccess.h"
#include "SmartData/SmartObject.h"
#include "SmartData/IAttribute.h"

class PartyTacticEntry;
extern "C" void __cdecl _invalid_parameter_noinfo(void);
typedef ECBase::ECDynArray<PartyTacticEntry*> TacticArray;
template<> void std::vector<PartyTacticEntry*>::resize(unsigned);
typedef SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> IntAttr;

extern "C" void __cdecl _invalid_parameter_noinfo();

class PartyTacticEntry;

namespace Gff4 {
}

class CScriptEvent;
class TutorialControl {
public:
    void SendEvent(int type, CScriptEvent* ev);
};
extern CClientExoApp* g_clientExoApp;

// From src/AI/0x007AD9B0_PartyTactics_WriteEntriesToSave.cpp
// FUNCTION: 0x007AD9B0
void PartyTactics::WriteEntriesToSave(Gff4::BlockRef* saveBlock, ECBase::ECDynArray<PartyTacticEntry*>* entryVector)
{
    Gff4::BlockRef list;
    Gff4::BlockRef elem;
    saveBlock->GetStructListField(&list, 0x41b8);
    if (list.block != 0) {
        ECBase::ECDynArray<PartyTacticEntry*>& ev = *entryVector;
        unsigned int count = ev.size();
        list.ResizeList(count);
        for (unsigned int index = 0; index < count; ++index) {
            list.GetStructListElement(&elem, index);
            (ev[index])->WriteToSave(&elem);
        }
    }
}

// From src/AI/0x007ADA40_PartyTactics_GetEntryAt.cpp
// FUNCTION: 0x007ADA40
void* PartyTactics::GetEntryAt(unsigned int index)
{
    PartyTacticEntry* result = 0;
    if (index < tacticsList.GetValueAddress()->size())
        result = (*tacticsList.GetValueAddress())[index];
    return result;
}

// From src/AI/0x007AE4B0_PartyTactics_HandleMessage_LoadPresetMessage.cpp
// FUNCTION: 0x007AE4B0
bool PartyTactics::HandleMessage_LoadPresetMessage(void* message)
{
    int* msg = (int*)message;
    SmartData::Attribute<bool>* volatile dirtyPtr = &dirty;
    *(bool*)dirty.GetValueAddress() = false;
    if (msg[2] == 2) {
        *(bool*)enabled.GetValueAddress() = true;
        enabled.NotifyObservers();
        int index = msg[1];
        if (index >= 0) {
            ECBase::ECDynArray<SmartData::Attribute<int> >* ids =
                (ECBase::ECDynArray<SmartData::Attribute<int> >*)presetIdList.GetValueAddress();
            int count = ids->InlineSize();
            if (index < count) {
                SmartData::Attribute<int>* a = (SmartData::Attribute<int>*)ids->GetAt(index);
                int presetId = a->Get();
                if (presetId != 0) {
                    SetPresetId(presetId);
                    if (g_clientExoApp->GetModule() != 0 && g_clientExoApp->GetModule()->field_0x498 != 0) {
                        CCModule* m = g_clientExoApp->GetModule();
                        m->field_0x498->SendEvent(0x430, 0);
                    }
                }
            }
        }
    } else if (msg[2] == 1) {
        *(bool*)enabled.GetValueAddress() = true;
        enabled.NotifyObservers();
        int index = msg[1];
        if (index >= 0) {
            int count = customPresets.InlineSize();
            if (index < count) {
                ECBase::ECDynArray<PartyTacticEntry*>* src = (ECBase::ECDynArray<PartyTacticEntry*>*)customPresets.At(index);
                CopyEntryValues(tacticsList.GetValueAddress(), src);
                *(int*)presetIndex.GetValueAddress() = msg[1];
                *(int*)presetType.GetValueAddress() = 1;
                presetType.NotifyObservers();
                presetIndex.NotifyObservers();
                tacticsList.NotifyObservers();
                if (g_clientExoApp->GetModule() != 0 && g_clientExoApp->GetModule()->field_0x498 != 0) {
                    CCModule* m = g_clientExoApp->GetModule();
                    m->field_0x498->SendEvent(0x430, 0);
                }
            }
        }
    } else {
        *(bool*)enabled.GetValueAddress() = false;
        enabled.NotifyObservers();
        *(int*)presetIndex.GetValueAddress() = 0;
        *(int*)presetType.GetValueAddress() = 0;
        presetType.NotifyObservers();
        presetIndex.NotifyObservers();
        ECBase::ECDynArray<PartyTacticEntry*>* list = tacticsList.GetValueAddress();
        for (unsigned int i = 0; i < ((std::vector<unsigned int>*)list)->size(); ++i) {
            (*list)[i]->Reset();
            SmartData::Attribute<bool>& flag = (*list)[i]->enabled;
            flag.Set(false);
        }
        tacticsList.NotifyObservers();
    }
    dirtyPtr->NotifyObservers();
    return true;
}
// end

// From src/AI/0x007AF2E0_PartyTactics_ResizeEntries.cpp
// FUNCTION: 0x007AF2E0
void PartyTactics::ResizeEntries(ECBase::ECDynArray<PartyTacticEntry*>* entries, unsigned n)
{
 unsigned old = entries->size();
 for (unsigned i=n; i<old; ++i) {
  if ((*entries)[i]) {
   delete (*entries)[i];
   (*entries)[i] = 0;
  }
 }
 entries->resize(n);
 for (unsigned j=old; j<n; ++j) {
  (*entries)[j] = new PartyTacticEntry;
 }
}

// From src/AI/0x007AFBF0_PartyTactics_Load.cpp
// FUNCTION: 0x007AFBF0
void PartyTactics::Load(Gff4::BlockRef* root)
{
    if (root->block != 0) {
        Gff4::BlockRef a = root->GetStructField(0x41b6);
        if (a.block != 0) {
            {
                int zero = 0;
                enabled.Set(a.GetUInt8(0x41b7, (unsigned char*)&zero) != 0);
            }
            if (a.HasField(0x41c0)) {
                {
                    unsigned char def = (unsigned char)dirty.Get();
                    dirty.Set(a.GetUInt8(0x41c0, &def) != 0); }

                {

                    unsigned char def = (unsigned char)presetType.Get();

                    presetType.Set(a.GetUInt8(0x41c1, &def)); }

                {

                    unsigned char def = (unsigned char)presetIndex.Get();

                    presetIndex.Set(a.GetUInt8(0x41c2, &def)); }


                Gff4::BlockRef L;
                a.GetStructFieldRef(&L, 0x41c3);
                if (L.block != 0) {
                    unsigned int count = L.GetListCount();
                    ECBase::ECDynArray<IntAttr>* ids =
                        presetIdList.GetValueAddress();
                    ids->Resize(count);
                    unsigned int i = 0;
                    if (count > 0) {
                    do {
                        (*ids)[i].Set(L.GetListElementByte(i));
                    } while (++i < count);
                    }
                }


                Gff4::BlockRef list;
                a.GetStructListField(&list, 0x41c4);
                if (list.block != 0) {
                    unsigned int cnt = (VC8VectorFirst(customPresets) == 0) ? 0 : (unsigned int)(VC8VectorLast(customPresets) - VC8VectorFirst(customPresets));
                    unsigned int lc = list.GetListCount();
                    if (cnt < lc) {
                        cnt = (VC8VectorFirst(customPresets) == 0) ? 0 : (unsigned int)(VC8VectorLast(customPresets) - VC8VectorFirst(customPresets));
                    } else {
                        cnt = list.GetListCount();
                    }
                    unsigned int k = 0;
                    if (cnt > 0) {
                        do {

                            Gff4::BlockRef tmp;
                            list.GetStructListElement(&tmp, k);
                            if (tmp.block != 0) {
                                ReadEntriesFromSave(&tmp, &customPresets[k]);
                            }
                        } while (++k < cnt);
                    }
                }
            }
            ReadEntriesFromSave(&a, tacticsList.GetValueAddress());
        }
    }
}

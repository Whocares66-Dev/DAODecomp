// Candidate for 0x006985F0 CCObject::DeliverEventScript.
#include "CCObject.h"
#include "CCArea.h"
#include "CCModule.h"
#include "CScriptEvent.h"
#include "SmartData/Attribute.h"
#include <vector>
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "CVirtualMachine.h"
#include "CClientExoApp.h"

// out of line in the exe (0x0067D390)
template<> std::vector<unsigned int>::size_type std::vector<unsigned int>::size() const;

namespace SpellRimSlots {
void OnScriptEvent(void* event);
}
// FUNCTION: 0x006985F0
void CCObject::DeliverEventScript(CScriptEvent*& ev, ECBase::ECString* name)
{
    if (!ev)
        return;
    {
        CScriptEvent* tmp = 0;

        int eventType = ev->type;
        int enabled = IsEventEnabled(eventType);
        CScriptEvent* checked = ev;
        if (!enabled) {
            if (checked) { delete checked; ev = 0; }
            return;
        }
        if (name->size() == 0) {
            if (ev) { delete ev; ev = 0; }
            return;
        }
        {
            CScriptEvent* oldCur = currentScriptEvent;
            currentScriptEvent = ev;
            CScriptEvent* current = ev;
            int target = current->target;
            if (target == -1)
                current->target = CGameObject_data.Get();
            SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>& objectId = CGameObject_data;
            int type = ev->type;
            int id = objectId.Get();
            g_pVirtualMachine->RunScript(name, id, 1, type);
            SpellRimSlots::OnScriptEvent(ev);
            int listenerType = ev->type;
            void* entry = FindEventEntry(listenerType);
            if (entry != 0) {
                ECBase::ECDynArray<unsigned int>* vec = (ECBase::ECDynArray<unsigned int>*)((char*)entry + 4);
                if (vec != 0) {
                    unsigned int i = 0;
                    if (i < (unsigned int)vec->size()) {
                        do {
                            CClientExoApp* app = g_clientExoApp;
                            CGameObject* obj = app->GetGameObjectById(
                                *(int*)vec->At(i));
                            if (obj != 0 && IsEventEnabled(0x15) == 1) {
                                tmp = new CScriptEvent();
                                tmp->type = 0x15;
                                tmp->creator = CGameObject_data.Get();
                                if (obj->vf18() != 0) {
                                    CCObject* o = (CCObject*)obj->vf18();
                                    o->redirectedEvent = ev;
                                    o->RunEventScript(tmp);
                                    o->redirectedEvent = 0;
                                } else if (obj->typeId == 4) {
                                    CCArea* a = (CCArea*)obj->vf08();
                                    a->redirectedEvent = ev;
                                    a->RunAreaEventScript(tmp);
                                    a->redirectedEvent = 0;
                                } else if (obj->typeId == 3) {
                                    CCModule* m = (CCModule*)obj->vf1C();
                                    m->redirectedEvent = ev;
                                    m->RunEventScripts(tmp);
                                    m->redirectedEvent = 0;
                                }
                            }
                            ++i;
                        } while (i < (unsigned int)vec->size());
                    }
                }
            }
            if (ev) {
                delete ev;
                ev = 0;
            }
            currentScriptEvent = oldCur;
        }
    }
}


// Candidate for 0x006985F0 CCObject::DeliverEventScript.

#include "SmartData/Attribute.h"
#include <vector>
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"

// out of line in the exe (0x0067D390)
template<> std::vector<unsigned int>::size_type std::vector<unsigned int>::size() const;

class CScriptEvent {
public:
    virtual ~CScriptEvent();
    char pad4[0x1C];
    int type;      // 0x20
    int creator;   // 0x24
    int target;    // 0x28
    char pad2c[0x50 - 0x2C];
    CScriptEvent();
};

#include <CGameObject.h>

class CVirtualMachine {
public:
    void RunScript(ECBase::ECString* name, unsigned int obj, int flag, int type);
};
extern CVirtualMachine* g_pVirtualMachine;

class CClientExoApp {
public:
    CGameObject* GetGameObjectById(int id);
};
extern CClientExoApp* g_clientExoApp;


class SpellRimSlots {
public:
    static void OnScriptEvent(void* event);
};

class CCArea {
public:
    char pad0[0x3C8];
    CScriptEvent* redirectedEvent;
    void RunAreaEventScript(CScriptEvent* ev);
};

class CCModule {
public:
    char pad0[0x38C];
    CScriptEvent* redirectedEvent;
    void RunEventScripts(CScriptEvent* ev);
};

class CCObject {
public:
    char pad0[4];
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr4;
    char pad1[0x2A8 - 0x14];
    CScriptEvent* currentScriptEvent;   // 0x2A8
    CScriptEvent* redirectedEvent;      // 0x2AC

    int IsEventEnabled(unsigned int key);
    void* FindEventEntry(int eventType);
    void RunEventScript(CScriptEvent** ev);
    void DeliverEventScript(CScriptEvent*& ev, ECBase::ECString* name);
};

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
                current->target = attr4.Get();
            SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>& objectId = attr4;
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
                            CGameObject* obj = (CGameObject*)app->GetGameObjectById(
                                *(int*)vec->At(i));
                            if (obj != 0 && IsEventEnabled(0x15) == 1) {
                                tmp = new CScriptEvent();
                                tmp->type = 0x15;
                                tmp->creator = attr4.Get();
                                if (obj->vf18() != 0) {
                                    CCObject* o = (CCObject*)obj->vf18();
                                    o->redirectedEvent = ev;
                                    o->RunEventScript(&tmp);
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


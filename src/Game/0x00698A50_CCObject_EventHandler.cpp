#include "CVirtualMachine.h"
#include "CCObject.h"
#include "CScriptEvent.h"
#include "CGameEffect.h"

// FUNCTION: 0x00698A50
void CCObject::EventHandler(int event, int a, void* data, int b, int c)
{
    if (event == 1) {
        void* d = data;
        if (d != 0) {
            g_pVirtualMachine->RunScriptSituation((void**)d, CGameObject_data.Get(), event);
            return;
        }
    }
    else if (event == 0x1c) {
        void* d = data;
        if (d != 0) {
            g_VirtualMachine->RunScriptSituation((void**)d, CGameObject_data.Get(), 1);
            return;
        }
    }
    else {
        if (event == 3) {
            Play((int)data, 1.0f, -2.0f, 1);
            return;
        }
        if (event == 4) {
            OnAnimationEvent(data, false);
            return;
        }
        if (event == 10) {
            CScriptEvent* p = (CScriptEvent*)data;
            RunEventScript(p);
            return;
        }
        if (event == 8 || event == 0x13) {
            CDataArrays* d = (CDataArrays*)data;
            if (d == 0) {
                return;
            }
            int o = d->GetObject(0);
            if (o != a) {
                return;
            }
        }
        else if (event == 0x1d) {
            currentScriptEvent = (CScriptEvent*)data;
        }
        else {
            if (event == 0xb) {
                if (destroyable == 0) {
                    return;
                }
                RemoveFromArea();
                delete this;
                return;
            }
            if (event == 5) {
                AddEffect(data);
                return;
            }
            if (event == 0xe) {
                if (data == 0) {
                    return;
                }
                RemoveEffectById(((CGameEffect*)data)->id);
                return;
            }
            if (event == 2) {
                RemoveFromArea();
            }
            return;
        }
        int g = CGameObject_data.Get();
        g_pVirtualMachine->RunScript((ECBase::ECString*)((CDataArrays*)data)->GetString(0), g, 1, -1);
    }
}

#include "CClientExoApp.h"
#include "ClientScriptCommand.h"
#include "CVirtualMachine.h"
#include "ScriptArray.h"
#include "ECBase/ECDynArray.h"
#include "EffectsHolder.h"
#include "CGameObject.h"

// out of line in the exe (0x0067D390)
template<> std::vector<void*>::size_type std::vector<void*>::size() const;

// FUNCTION: 0x006DB1F0
int ClientScriptCommand::GETEFFECTS(int effectType, int argc)
{
    int obj;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    int type;
    if (g_VirtualMachine->StackPopInteger(&type) == 0)
        return -639;
    int flag;
    if (g_VirtualMachine->StackPopInteger(&flag) == 0)
        return -639;
    if (flag == -1)
        flag = 0;
    int creator = -1;
    if (argc > 3) {
        if (g_VirtualMachine->StackPopObject(&creator) == 0)
            return -639;
    }
    int durationType = 0;
    if (argc > 4) {
        if (g_VirtualMachine->StackPopInteger(&durationType) == 0)
            return -639;
    }
    int effectId = -1;
    if (argc > 5) {
        if (g_VirtualMachine->StackPopInteger(&effectId) == 0)
            return -639;
    }
    CGameObject* go = g_clientExoApp->GetGameObjectById(obj);
    EffectsHolder* holder = 0;
    if (go != 0)
        holder = (EffectsHolder*)go->AsEffectsHolder();
    ScriptArray::StructureArray* vec = new ScriptArray::StructureArray();
    if (holder != 0)
        holder->CollectMatchingEffects(vec, type, creator, flag, effectId, durationType);
    if (effectType == 0x49) {
        ScriptArray* arr = new ScriptArray(3, vec);
        if (g_VirtualMachine->StackPushArray(arr) == 0)
            return -638;
        delete arr;
    } else if (effectType == 0x4a) {
        unsigned int n = vec->size();
        int r = 0u < n;
        if (g_VirtualMachine->StackPushInteger(r) == 0)
            return -638;
    }
    delete vec;
    return 0;
}


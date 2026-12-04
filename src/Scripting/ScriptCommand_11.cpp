#include "ScriptVariableTable.h"
#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>
#include "ScriptVariableKey.h"
#include "CClientExoApp.h"
#include "CCArea.h"
#include "CCModule.h"
#include "CCObject.h"
#include "CScriptLocation.h"
#include "Math/Vector3.h"
#include "Math/Vector4f.h"
#include "EclipseGame.h"
#include "OnlineFeatures.h"
#include "OfferManager.h"
#include "AddInsManager.h"
#include "Scripting/VMOpcodes.h"

namespace ScriptType = Scripting::ScriptType;
namespace VMError = Scripting::VMError;

template <class T> static __forceinline ScriptVariableTable *GetVariables(T *object, ScriptVariableTable T::*member)
{
    return &(object->*member);
}

template <class T> static __forceinline ScriptVariableTable *GetVariables(int object, ScriptVariableTable T::*member)
{
    return &(reinterpret_cast<T *>(object)->*member);
}

// From src/Scripting/0x00656420_ScriptCommand_SETLOCALFLOAT.cpp
// FUNCTION: 0x00656420
int ScriptCommand::SETLOCALFLOAT(int, int)
{
    struct Locals
    {
        __declspec(align(4)) unsigned char key[sizeof(ScriptVariableKey)];
        ECBase::ECString name;
    } locals;
    int objectId;
    float value;
    if (g_pVirtualMachine->StackPopObject(&objectId) == 0)
    {
        return VMError::StackUnderflow;
    }
    if (g_pVirtualMachine->StackPopString(&locals.name) == 0)
    {
        return VMError::StackUnderflow;
    }
    if (g_pVirtualMachine->StackPopFloat(&value) == 0)
    {
        return VMError::StackUnderflow;
    }
    CGameObject *obj = g_clientExoApp->GetGameObjectById(objectId);
    if (obj != 0)
    {
        ScriptVariableTable *backend;
        if (obj->objectType == 4)
        {
            backend = GetVariables(obj->AsArea(), &CCArea::variableTable);
        }
        else if (obj->objectType == 3)
        {
            backend = GetVariables(obj->AsModule(), &CCModule::variableTable);
        }
        else
        {
            if (obj->AsObject() == 0)
            {
                return 0;
            }
            backend = GetVariables(obj->AsObject(), &CCObject::scriptVariables);
        }
        if (backend != 0)
        {
            reinterpret_cast<ScriptVariableKey *>(locals.key)
                ->ScriptVariableKey_wstring(g_pVirtualMachine->GetDword_0x0(), &locals.name, 1);
            backend->ForScript_SetLocalFloat((const ScriptVariableKey *)&locals.key, value, 0, true);
        }
    }
    return 0;
}

// From src/Scripting/0x0065B630_ScriptCommand_GETFACINGFROMLOCATION.cpp
// FUNCTION: 0x0065B630
int ScriptCommand::GETFACINGFROMLOCATION(int, int)
{
    CScriptLocation *obj;
    if (g_pVirtualMachine->StackPopEngineStructure(ScriptType::Location - ScriptType::EngineStructure,
                                                   (void **)(int *)&obj) == 0)
        return VMError::StackUnderflow;
    Math::Vector4f tmp;
    tmp.x = obj->orientation.x;
    tmp.y = obj->orientation.y;
    tmp.z = obj->orientation.z;
    Math::Vector4f n;
    Vector3::Normalized(reinterpret_cast<Vector3 *>(&n), reinterpret_cast<const Vector3 *>(&tmp));
    n.y = n.y * -1.0;
    float angle = Vector3::ToAngle(reinterpret_cast<const Vector3 &>(n));
    if (g_pVirtualMachine->StackPushFloat(angle) == 0)
        return VMError::StackOverflow;
    if (obj != 0)
    {
        CScriptLocation *p = obj;
        p->~CScriptLocation();
        ::operator delete(p);
    }
    return 0;
}

// From src/Scripting/0x0066D930_ScriptCommand_ISPRCAVAILABLE.cpp
// FUNCTION: 0x0066D930
int ScriptCommand::ISPRCAVAILABLE(int, int)
{
    int available = 0;
    if (EclipseGame::Get() != 0)
    {
        if (EclipseGame::Get() != 0)
        {
            EclipseGame *g = EclipseGame::Get();
            AddInsManager *mgr = g->GetAddInManager();
            int addCount = mgr->InlineSize();
            bool hasAddIns = addCount > 0;
            bool hasOffers = false;
            OnlineFeatures *f = EclipseGame::Get()->GetOnlineFeatures();
            OfferManager *offers = f->offerMgr;
            if (offers != 0)
            {
                int n = offers->addIns0.InlineSize();
                hasOffers = n > 0;
            }
            if (hasAddIns || hasOffers)
                available = 1;
            else
                available = 0;
        }
    }
    int r = g_pVirtualMachine->StackPushInteger(available);
    return r != 0 ? 0 : VMError::StackOverflow;
}

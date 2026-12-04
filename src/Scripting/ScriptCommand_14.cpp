#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>
#include "ScriptVariableKey.h"
#include "ECBase/ECString.h"
#include <xmmintrin.h>
#include "ScriptVariableTable.h"
#include "CClientExoApp.h"
#include "CCArea.h"
#include "CCModule.h"
#include "CCObject.h"
#include "CScriptLocation.h"
#include "Math/Vector3.h"
#include "Math/Vector4f.h"

template <class T> static __forceinline ScriptVariableTable *GetVariables(T *object, ScriptVariableTable T::*member)
{
    return &(object->*member);
}

template <class T> static __forceinline ScriptVariableTable *GetVariables(int object, ScriptVariableTable T::*member)
{
    return &(reinterpret_cast<T *>(object)->*member);
}

// From src/Scripting/0x00656BC0_ScriptCommand_GETLOCALLOCATION.cpp
// FUNCTION: 0x00656BC0
int ScriptCommand::GETLOCALLOCATION(int, int)
{
    ECBase::ECString name;
    CScriptLocation *found = 0;
    int objId;
    unsigned int keyStorage[2];
    ScriptVariableKey &key = *(ScriptVariableKey *)keyStorage;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return -639;
    CGameObject *obj = g_clientExoApp->GetGameObjectById(objId);
    if (obj != 0)
    {
        ScriptVariableTable *table = 0;
        if (obj->objectType == 4)
        {
            table = GetVariables(obj->AsArea(), &CCArea::variableTable);
        }
        else if (obj->objectType == 3)
        {
            table = GetVariables(obj->AsModule(), &CCModule::variableTable);
        }
        else if (obj->AsObject() != 0)
        {
            table = GetVariables(obj->AsObject(), &CCObject::scriptVariables);
        }
        if (table != 0)
        {
            key.ScriptVariableKey_wstring(g_pVirtualMachine->GetDword_0x0(), &name, 1);
            found = table->ForScript_GetLocalLocation(&key);
        }
    }
    if (g_pVirtualMachine->StackPushEngineStructure(1, found) == 0)
        return -638;
    if (found != 0)
    {
        found->~CScriptLocation();
        ::operator delete(found);
    }
    return 0;
}

// From src/Scripting/0x0065B860_ScriptCommand_SETLOCATIONORIENTATION.cpp
// FUNCTION: 0x0065B860
int ScriptCommand::SETLOCATIONORIENTATION(int, int)
{
    Math::Vector4f v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    CScriptLocation *obj = 0;
    if (g_pVirtualMachine->StackPopEngineStructure(1, (void **)&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopVector(&v.x) == 0)
        return -639;
    Math::Vector4f n;
    v.v = *reinterpret_cast<const __m128 *>(
        Vector3::Normalized(reinterpret_cast<Vector3 *>(&n), reinterpret_cast<const Vector3 *>(&v)));
    obj->orientation.simd = v.v;
    if (g_pVirtualMachine->StackPushEngineStructure(1, obj) == 0)
        return -638;
    if (obj != 0)
    {
        CScriptLocation *p = obj;
        p->~CScriptLocation();
        ::operator delete(p);
    }
    return 0;
}

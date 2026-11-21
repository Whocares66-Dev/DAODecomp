#include "../../include/ScriptArray.h"

void* __cdecl operator_new(unsigned int size);

void* operator new(unsigned int size);

namespace std {
class wstring;
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    void DeleteAllAndClear(char free);
};
}

struct ScriptElemA { int v; };

struct ScriptElemB { int v; };

void* operator_new(unsigned int size);

namespace ECMemory {
void operator_delete(void* p);
}

// From src/Scripting/0x00A2D010_ScriptArray_ElementType.cpp
// FUNCTION: 0x00A2D010
int ScriptArray::ElementType(int type)
{
    int iVar1;

    iVar1 = type - 0x40;
    switch (type) {
    case 0x40:
        return 3;
    case 0x41:
        return 4;
    case 0x42:
        return 5;
    case 0x44:
        return 0x60;
    case 0x43:
        return 6;
    default:
        iVar1 = type;
        break;
    case 0x50:
    case 0x51:
    case 0x52:
    case 0x53:
    case 0x54:
    case 0x55:
    case 0x56:
    case 0x57:
    case 0x58:
    case 0x59:
        break;
    }
    return iVar1;
}

// From src/Scripting/0x00A2D260_ScriptArray_ScriptArray_constScriptArray.cpp
// FUNCTION: 0x00A2D260
ScriptArray::ScriptArray(const ScriptArray& other)
{
    if (&other == 0) {
        tag = 0x40;
        ref = 0;
        return;
    }

    tag = other.tag;
    switch (tag) {
    case 0x40:
        if (other.ref != 0)
            ref = new ScriptArrayRef(*other.ref);
        else
            ref = 0;
        break;
    case 0x41:
        if (other.ref != 0)
            ref = new ScriptArrayRef(*other.ref);
        else
            ref = 0;
        break;
    case 0x43:
        if (other.ref != 0)
            ref = new ScriptArrayRef(*other.ref);
        else
            ref = 0;
        break;
    case 0x42:
        if (other.ref != 0)
            ref = new ScriptArrayRef(*other.ref);
        else
            ref = 0;
        break;
    case 0x44:
        if (other.ref != 0)
            ref = new ScriptArrayRef(*other.ref);
        else
            ref = 0;
        break;
    case 0x50:
    case 0x51:
    case 0x52:
    case 0x53:
    case 0x54:
    case 0x55:
    case 0x56:
    case 0x57:
    case 0x58:
    case 0x59:
        if (other.ref != 0)
            ref = new ScriptArrayRef(*other.ref);
        else
            ref = 0;
        break;
    }
}

// From src/Scripting/0x00A2D330_ScriptArray_GetIntVector.cpp
// FUNCTION: 0x00A2D330
void* ScriptArray::GetIntVector()
{
    if (tag == 0x40 && ref != 0) {
        return ref->elements;
    }
    return 0;
}

// From src/Scripting/0x00A2D350_ScriptArray_GetFloatVector.cpp
// FUNCTION: 0x00A2D350
void* ScriptArray::GetFloatVector()
{
    if (tag == 0x41 && ref != 0) {
        return ref->elements;
    }
    return 0;
}

// From src/Scripting/0x00A2D370_ScriptArray_GetStringVector.cpp
// FUNCTION: 0x00A2D370
void* ScriptArray::GetStringVector()
{
    if (tag == 0x42 && ref != 0) {
        return ref->elements;
    }
    return 0;
}

// From src/Scripting/0x00A2D390_ScriptArray_GetResourceVector.cpp
// FUNCTION: 0x00A2D390
void* ScriptArray::GetResourceVector()
{
    if (tag == 0x44 && ref != 0) {
        return ref->elements;
    }
    return 0;
}

// From src/Scripting/0x00A2D3B0_ScriptArray_GetObjectVector.cpp
// FUNCTION: 0x00A2D3B0
void* ScriptArray::GetObjectVector()
{
    if (tag == 0x43 && ref != 0) {
        return ref->elements;
    }
    return 0;
}

// From src/Scripting/0x00A2D3D0_ScriptArray_GetStructureVector.cpp
// FUNCTION: 0x00A2D3D0
void* ScriptArray::GetStructureVector()
{
    if (ref != 0 && (tag == 0x50 || tag == 0x51 || tag == 0x52 || tag == 0x53 ||
                     tag == 0x54 || tag == 0x55 || tag == 0x56 || tag == 0x57 ||
                     tag == 0x58 || tag == 0x59)) {
        return ref->elements;
    }
    return 0;
}

// From src/Scripting/0x00A2DB80_ScriptArray_Size.cpp
// FUNCTION: 0x00A2DB80
int ScriptArray::Size()
{
    int* p;
    switch (tag) {
    case 0x40:
        p = (int*)GetIntVector();
        return (p[1] == 0) ? 0 : (p[2] - p[1]) >> 2;
    case 0x41:
        p = (int*)GetFloatVector();
        break;
    case 0x43:
        p = (int*)GetObjectVector();
        break;
    case 0x42:
        p = (int*)GetStringVector();
        break;
    case 0x44:
        p = (int*)GetResourceVector();
        break;
    case 0x50:
    case 0x51:
    case 0x52:
    case 0x53:
    case 0x54:
    case 0x55:
    case 0x56:
    case 0x57:
    case 0x58:
    case 0x59:
        p = (int*)GetStructureVector();
        break;
    default:
        return 0;
    }
    int n = p[1];
    if (n != 0) {
        return (p[2] - n) >> 2;
    }
    return 0;
}

// From src/Scripting/0x00A2E3E0_ScriptArray_ScriptArray.cpp
// FUNCTION: 0x00A2E3E0
ScriptArray::ScriptArray(std::vector<unsigned int>* intVector)
{
    tag = 0x40;
    ref = new ScriptArrayRef(new std::vector<unsigned int>(*(std::vector<unsigned int>*)intVector));
}

// From src/Scripting/0x00A2E490_ScriptArray_ScriptArray.cpp
// FUNCTION: 0x00A2E490
ScriptArray::ScriptArray(std::vector<int>* objectVector)
{
    tag = 0x43;
    ref = new ScriptArrayRef(new std::vector<int>(objectVector));
}

// From src/Scripting/0x00A2E5B0_ScriptArray_ScriptArray.cpp
// FUNCTION: 0x00A2E5B0
ScriptArray::ScriptArray(std::vector<float>* stringVector)
{
    tag = 0x42;
    ref = new ScriptArrayRef((void*)new std::vector<unsigned int>(stringVector));
}

// From src/Scripting/0x00A2E660_ScriptArray_ScriptArray.cpp
// FUNCTION: 0x00A2E660
ScriptArray::ScriptArray(int structureType, void* vector)
{
    tag = structureType + 0x50;
    ref = new ScriptArrayRef((void*)new std::vector<unsigned int>(vector));
}

// From src/Scripting/0x00A2E830_ScriptArray_ScriptArray.cpp
// FUNCTION: 0x00A2E830
ScriptArray::~ScriptArray()
{
    switch (tag) {
    case 0x40:
        if (ref) {
            delete ref; 
            return;
        }
        break;
    case 0x41:
        if (ref) {
            delete ref; _ReadBarrier(); _ReadWriteBarrier();
            return;
        }
        break;
    case 0x42:
        if (ref) {
            if (*ref->refCount == 1) {
                ((ECBase::ECDynArray<std::wstring*>*)ref->elements)->DeleteAllAndClear(0);
            }
            if (ref) {
                delete ref; _WriteBarrier();
                return;
            }
        }
        break;
    case 0x44:
        if (ref) {
            if (*ref->refCount == 1) {
                ((ECBase::ECDynArray<std::wstring*>*)ref->elements)->DeleteAllAndClear(0);
            }
            if (ref) {
                delete ref; _ReadBarrier(); _WriteBarrier();
                return;
            }
        }
        break;
    case 0x43:
        if (ref) {
            delete ref; _ReadWriteBarrier();
            return;
        }
        break;
    case 0x50:
    case 0x51:
    case 0x52:
    case 0x53:
    case 0x54:
    case 0x55:
    case 0x56:
    case 0x57:
    case 0x58:
    case 0x59:
        if (ref) {
            delete ref; _WriteBarrier(); _ReadBarrier();
        }
        break;
    }
}

// From src/Scripting/0x00A2E920_ScriptArray_ScriptArray.cpp
// FUNCTION: 0x00A2E920
ScriptArray::ScriptArray(int type)
{
    tag = type;
    ref = 0;
    ScriptArrayRef* r;
    switch (type) {
    case 0x40:
        r = new ScriptArrayRef((void*)new std::vector<unsigned int>(0U));
        break;
    case 0x41:
        r = new ScriptArrayRef(new std::vector<float>(0U));
        break;
    case 0x43:
        r = new ScriptArrayRef(new std::vector<ScriptElemA>(0U));
        break;
    case 0x42:
        r = new ScriptArrayRef(new std::vector<ScriptElemB>(0U));
        break;
    case 0x44:
        r = new ScriptArrayRef(new std::vector<ScriptElemB>(0U));
        break;
    default:
        return;
    case 0x50:
    case 0x51:
    case 0x52:
    case 0x53:
    case 0x54:
    case 0x55:
    case 0x56:
    case 0x57:
    case 0x58:
    case 0x59:
        r = new ScriptArrayRef(new std::vector<ScriptElemB>(0U));
        break;
    }
    ref = r;
}

// From src/Scripting/0x00A2F1D0_ScriptArray_Delete.cpp
// FUNCTION: 0x00A2F1D0
void __stdcall ScriptArray::Delete(ScriptArray* array)
{
    if (array != 0) {
        array->~ScriptArray();
        ECMemory::operator_delete(array);
    }
}


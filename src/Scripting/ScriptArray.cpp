#include "ScriptArray.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "Scripting/VMOpcodes.h"
#include "ECBase/ECDynArrayOps.h"

// FUNCTION: 0x00A2D010
int ScriptArray::ElementType(int type)
{
    int iVar1;

    iVar1 = type - kInt;
    switch (type)
    {
    case kInt:
        return Scripting::ScriptType::Int;
    case kFloat:
        return Scripting::ScriptType::Float;
    case kString:
        return Scripting::ScriptType::String;
    case kResource:
        return Scripting::ScriptType::Resource;
    case kObject:
        return Scripting::ScriptType::Object;
    default:
        iVar1 = type;
        break;
    case kStructure + 0:
    case kStructure + 1:
    case kStructure + 2:
    case kStructure + 3:
    case kStructure + 4:
    case kStructure + 5:
    case kStructure + 6:
    case kStructure + 7:
    case kStructure + 8:
    case kStructure + 9:
        break;
    }
    return iVar1;
}

// FUNCTION: 0x00A2D260
ScriptArray::ScriptArray(const ScriptArray &other)
{
    if (&other == 0)
    {
        type = kInt;
        ints = 0;
        return;
    }
    type = other.type;
    switch (type)
    {
    case kInt:
        if (other.ints != 0)
            ints = new ScriptArrayRef<IntArray>(*other.ints);
        else
            ints = 0;
        break;
    case kFloat:
        if (other.floats != 0)
            floats = new ScriptArrayRef<FloatArray>(*other.floats);
        else
            floats = 0;
        break;
    case kObject:
        if (other.objects != 0)
            objects = new ScriptArrayRef<ObjectArray>(*other.objects);
        else
            objects = 0;
        break;
    case kString:
        if (other.strings != 0)
            strings = new ScriptArrayRef<StringArray>(*other.strings);
        else
            strings = 0;
        break;
    case kResource:
        if (other.resources != 0)
            resources = new ScriptArrayRef<ResourceArray>(*other.resources);
        else
            resources = 0;
        break;
    case kStructure + 0:
    case kStructure + 1:
    case kStructure + 2:
    case kStructure + 3:
    case kStructure + 4:
    case kStructure + 5:
    case kStructure + 6:
    case kStructure + 7:
    case kStructure + 8:
    case kStructure + 9:
        if (other.structures != 0)
            structures = new ScriptArrayRef<StructureArray>(*other.structures);
        else
            structures = 0;
        break;
    }
}

// FUNCTION: 0x00A2D330
ScriptArray::IntArray *ScriptArray::GetIntVector()
{
    if (type == kInt && ints != 0)
        return ints->elements;
    return 0;
}

// FUNCTION: 0x00A2D350
ScriptArray::FloatArray *ScriptArray::GetFloatVector()
{
    if (type == kFloat && floats != 0)
        return floats->elements;
    return 0;
}

// FUNCTION: 0x00A2D370
ScriptArray::StringArray *ScriptArray::GetStringVector()
{
    if (type == kString && strings != 0)
        return strings->elements;
    return 0;
}

// FUNCTION: 0x00A2D390
ScriptArray::ResourceArray *ScriptArray::GetResourceVector()
{
    if (type == kResource && resources != 0)
        return resources->elements;
    return 0;
}

// FUNCTION: 0x00A2D3B0
ScriptArray::ObjectArray *ScriptArray::GetObjectVector()
{
    if (type == kObject && objects != 0)
        return objects->elements;
    return 0;
}

// FUNCTION: 0x00A2D3D0
ScriptArray::StructureArray *ScriptArray::GetStructureVector()
{
    if (structures != 0 &&
        (type == kStructure + 0 || type == kStructure + 1 || type == kStructure + 2 || type == kStructure + 3 ||
         type == kStructure + 4 || type == kStructure + 5 || type == kStructure + 6 || type == kStructure + 7 ||
         type == kStructure + 8 || type == kStructure + 9))
        return structures->elements;
    return 0;
}

// FUNCTION: 0x00A2DB80
int ScriptArray::Size()
{
    switch (type)
    {
    case kInt:
        return GetIntVector()->size();
    case kFloat:
        return GetFloatVector()->size();
    case kObject:
        return GetObjectVector()->size();
    case kString:
        return GetStringVector()->size();
    case kResource:
        return GetResourceVector()->size();
    case kStructure + 0:
    case kStructure + 1:
    case kStructure + 2:
    case kStructure + 3:
    case kStructure + 4:
    case kStructure + 5:
    case kStructure + 6:
    case kStructure + 7:
    case kStructure + 8:
    case kStructure + 9:
        return GetStructureVector()->size();
    }
    return 0;
}

// FUNCTION: 0x00A2E3E0
ScriptArray::ScriptArray(const IntArray *source)
{
    type = kInt;
    ints = new ScriptArrayRef<IntArray>(new IntArray(*source));
}

// FUNCTION: 0x00A2E490
ScriptArray::ScriptArray(const ObjectArray *source)
{
    type = kObject;
    objects = new ScriptArrayRef<ObjectArray>(new ObjectArray(*source));
}

// FUNCTION: 0x00A2E5B0
ScriptArray::ScriptArray(const StringArray *source)
{
    type = kString;
    strings = new ScriptArrayRef<StringArray>(new StringArray(*source));
}

// FUNCTION: 0x00A2E660
ScriptArray::ScriptArray(int structureType, const StructureArray *source)
{
    type = structureType + kStructure;
    structures = new ScriptArrayRef<StructureArray>(new StructureArray(*source));
}

// FUNCTION: 0x00A2E830
ScriptArray::~ScriptArray()
{
    switch (type)
    {
    case kInt:
        delete ints;
        break;
    case kFloat:
        delete floats;
        break;
    case kString:
        if (strings != 0)
        {
            if (*strings->refCount == 1)
                strings->elements->DeleteAll(false);
            delete strings;
        }
        break;
    case kResource:
        if (resources != 0)
        {
            if (*resources->refCount == 1)
                resources->elements->DeleteAll(false);
            delete resources;
        }
        break;
    case kObject:
        delete objects;
        break;
    case kStructure + 0:
    case kStructure + 1:
    case kStructure + 2:
    case kStructure + 3:
    case kStructure + 4:
    case kStructure + 5:
    case kStructure + 6:
    case kStructure + 7:
    case kStructure + 8:
    case kStructure + 9:
        delete structures;
        break;
    }
}

// FUNCTION: 0x00A2E920
ScriptArray::ScriptArray(int arrayType)
{
    type = arrayType;
    ints = 0;
    switch (arrayType)
    {
    case kInt:
        ints = new ScriptArrayRef<IntArray>(new IntArray());
        break;
    case kFloat:
        floats = new ScriptArrayRef<FloatArray>(new FloatArray());
        break;
    case kObject:
        objects = new ScriptArrayRef<ObjectArray>(new ObjectArray());
        break;
    case kString:
        strings = new ScriptArrayRef<StringArray>(new StringArray());
        break;
    case kResource:
        resources = new ScriptArrayRef<ResourceArray>(new ResourceArray());
        break;
    case kStructure + 0:
    case kStructure + 1:
    case kStructure + 2:
    case kStructure + 3:
    case kStructure + 4:
    case kStructure + 5:
    case kStructure + 6:
    case kStructure + 7:
    case kStructure + 8:
    case kStructure + 9:
        structures = new ScriptArrayRef<StructureArray>(new StructureArray());
        break;
    }
}

// FUNCTION: 0x00A2F1D0
void __stdcall ScriptArray::Delete(ScriptArray *array)
{
    delete array;
}

// The out-of-line ECDynArray members this unit calls (instantiated at the end of the unit).

#include "GraphicsStructures/ExportValue.h"

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
template<class T> class ECDynArray {
public:
    __forceinline unsigned int Size() const
    {
        return first == 0 ? 0 : static_cast<unsigned int>(last - first);
    }

    int pad;
    T* first;
    T* last;
};
}

namespace GraphicsStructures {
__forceinline bool IsTarget(const ExportValue& value, const void* target)
{
    if (value.valueType > 3)
        return false;

    switch (value.valueType) {
    case 0:
        return target == value.target;
    case 1:
        return target == value.target;
    case 2:
        return target == value.target;
    case 3:
        return target == value.intTarget;
    default:
        _invalid_parameter_noinfo();
    }
    return false;
}

class Object {
public:
    ExportValue* FindExportValueByTarget(const void* target);

private:
    __forceinline ExportValue& GetExportValue(unsigned int index)
    {
        if (index < exportValues.Size())
            return exportValues.first[index];
        return s_nullExportValue;
    }

    int pad0[0x1d4 / 4];
    ECBase::ECDynArray<ExportValue> exportValues;
    static ExportValue s_nullExportValue;
};
}

// FUNCTION: 0x00547C10
GraphicsStructures::ExportValue* GraphicsStructures::Object::FindExportValueByTarget(const void* target)
{
    unsigned int index = 0;
    ExportValue* found = 0;
    const unsigned int count = exportValues.Size();

    while (found == 0 && index < count) {
        if (IsTarget(GetExportValue(index), target))
            found = &GetExportValue(index);
        ++index;
    }
    return found;
}

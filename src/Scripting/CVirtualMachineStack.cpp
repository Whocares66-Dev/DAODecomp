#include "CVirtualMachineStack.h"
#include "CVirtualMachine.h"
#include "ScriptArray.h"
#include "CVirtualMachineCmdImplementer.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"

class CVirtualMachine;

void *__cdecl memcpy(void *dst, const void *src, unsigned int count);

void __cdecl Free(void *p);

template <> std::vector<int>::size_type std::vector<int>::size() const;

template <> std::vector<float>::size_type std::vector<float>::size() const;

template <> std::vector<unsigned int>::size_type std::vector<unsigned int>::size() const;

template <> std::vector<ECBase::PoolString *>::size_type std::vector<ECBase::PoolString *>::size() const;

template <> std::vector<ECBase::ECString *>::size_type std::vector<ECBase::ECString *>::size() const;

template <> std::vector<void *>::size_type std::vector<void *>::size() const;

template <> void *ECBase::ECDynArray<int>::At(unsigned int n);

template <> void *ECBase::ECDynArray<float>::At(unsigned int n);

template <> void *ECBase::ECDynArray<unsigned int>::At(unsigned int n);

template <> void *ECBase::ECDynArray<ECBase::PoolString *>::At(unsigned int n);

template <> void *ECBase::ECDynArray<ECBase::ECString *>::At(unsigned int n);

template <> void *ECBase::ECDynArray<void *>::At(unsigned int n);

namespace ScriptStrings
{
class ResourceString_FUN_0069BBD0 : public ECBase::PoolString
{
  public:
    ResourceString_FUN_0069BBD0(const ECBase::ECString &);
};
} // namespace ScriptStrings

namespace std
{
template <> vector<int>::size_type vector<int>::size() const;
}

namespace std
{
template <> void vector<int>::resize(size_type);
}

namespace std
{
template <> vector<float>::size_type vector<float>::size() const;
}

namespace std
{
template <> void vector<float>::resize(size_type);
}

namespace std
{
template <> vector<unsigned int>::size_type vector<unsigned int>::size() const;
}

namespace std
{
template <> void vector<unsigned int>::resize(size_type);
}

namespace std
{
template <> vector<ECBase::PoolString *>::size_type vector<ECBase::PoolString *>::size() const;
}

namespace std
{
template <> void vector<ECBase::PoolString *>::resize(size_type);
}

namespace std
{
template <> vector<ECBase::ECString *>::size_type vector<ECBase::ECString *>::size() const;
}

namespace std
{
template <> void vector<ECBase::ECString *>::resize(size_type);
}

namespace std
{
template <> vector<void *>::size_type vector<void *>::size() const;
}

namespace std
{
template <> void vector<void *>::resize(size_type);
}

template <class T> __forceinline void GrowArrayForElement(std::vector<T> &array, unsigned int element)
{
    if (element >= array.size())
    {
        array.resize(element + 1);
    }
}

__forceinline int WriteTypedArrayElement(CVirtualMachineStack *stack, ScriptArray *array, int elementType,
                                         const int *savedValues, CVirtualMachine *vm, int valueIndex,
                                         unsigned int element)
{
    switch (elementType)
    {
    case 3: {
        ScriptArray::IntArray *elements = array->GetIntVector();
        if (elements != 0)
        {
            GrowArrayForElement(*elements, element);
            *static_cast<int *>(elements->At(element)) = stack->values[valueIndex];
        }
        break;
    }
    case 4: {
        ScriptArray::FloatArray *elements = array->GetFloatVector();
        if (elements != 0)
        {
            GrowArrayForElement(*elements, element);
            *static_cast<float *>(elements->At(element)) = reinterpret_cast<const float *>(stack->values)[valueIndex];
        }
        break;
    }
    case 6: {
        ScriptArray::ObjectArray *elements = array->GetObjectVector();
        if (elements != 0)
        {
            GrowArrayForElement(*elements, element);
            *static_cast<unsigned int *>(elements->At(element)) = static_cast<unsigned int>(stack->values[valueIndex]);
        }
        break;
    }
    case 5: {
        ScriptArray::StringArray *elements = array->GetStringVector();
        if (elements != 0)
        {
            ECBase::PoolString *newValue =
                new ECBase::PoolString(*reinterpret_cast<const ECBase::PoolString *>(stack->values[valueIndex]));
            GrowArrayForElement(*elements, element);
            if (*static_cast<ECBase::PoolString **>(elements->At(element)) != 0)
            {
                ECBase::PoolString *old = *static_cast<ECBase::PoolString **>(elements->At(element));
                if (old != 0)
                {
                    old->ECBase::PoolString::~basic_string();
                    ::operator delete(old);
                }
                *static_cast<ECBase::PoolString **>(elements->At(element)) = 0;
            }
            *static_cast<ECBase::PoolString **>(elements->At(element)) = newValue;
        }
        break;
    }
    case 0x60: {
        ScriptArray::ResourceArray *elements = array->GetResourceVector();
        if (elements != 0)
        {
            ECBase::ECString *newValue =
                reinterpret_cast<ECBase::ECString *>(new ScriptStrings::ResourceString_FUN_0069BBD0(
                    *reinterpret_cast<const ECBase::ECString *>(stack->values[valueIndex])));
            GrowArrayForElement(*elements, element);
            if (*static_cast<ECBase::ECString **>(elements->At(element)) != 0)
            {
                ECBase::PoolString *old = *static_cast<ECBase::ECString **>(elements->At(element));
                if (old != 0)
                {
                    old->ECBase::PoolString::~basic_string();
                    ::operator delete(old);
                }
                *static_cast<ECBase::ECString **>(elements->At(element)) = 0;
            }
            *static_cast<ECBase::ECString **>(elements->At(element)) = newValue;
        }
        break;
    }
    case 0x10:
    case 0x11:
    case 0x12:
    case 0x13:
    case 0x14:
    case 0x15:
    case 0x16:
    case 0x17:
    case 0x18:
    case 0x19: {
        ScriptArray::StructureArray *elements = array->GetStructureVector();
        if (elements != 0)
        {
            CVirtualMachineCmdImplementer *implementer = vm->implementer;
            void *copiedValue = implementer->CopyGameDefinedStructure(
                elementType - 0x10, reinterpret_cast<void *>(savedValues[valueIndex]));
            GrowArrayForElement(*elements, element);
            *static_cast<void **>(elements->At(element)) = copiedValue;
        }
        break;
    }
    }
    return 1;
}

// From src/Scripting/0x00A2D090_CVirtualMachineStack_SetCellType.cpp
// FUNCTION: 0x00A2D090
void CVirtualMachineStack::SetCellType(int type, int index)
{
    this->tags[index] = type;
    if (type == 5 || type == 0x60)
        goto zc;
    if ((unsigned)(type - 0x10) <= 9)
        goto ze;
    if (type >= 0x40 && type <= 0x59)
        goto zc;
    if (type == 0x44)
        goto zc;
    if (type == 3)
        goto ze;
    if (type == 4)
    {
        ((float *)this->values)[index] = 0.0f;
        return;
    }
    if (type == 6)
    {
        this->values[index] = -1;
    }
    return;
zc:
    this->values[index] = 0;
    return;
ze:
    this->values[index] = 0;
}

// From src/Scripting/0x00A2D110_CVirtualMachineStack_AddToInteger.cpp
// FUNCTION: 0x00A2D110
int CVirtualMachineStack::AddToInteger(int index, int delta)
{
    if (index >= 0 && this->owner != 0 && this->tags[index] == 3)
    {
        int *p = this->values;
        this->values[index] += delta;
        return (int)&p[index];
    }
    return index;
}

// From src/Scripting/0x00A2D420_CVirtualMachineStack_PushCell.cpp
// FUNCTION: 0x00A2D420
void CVirtualMachineStack::PushCell(int tag)
{
    if (this->sp == this->capacity)
    {
        this->capacity += 0x100;
        int *dst = new int[this->capacity];
        int *dst2 = new int[this->capacity];
        if (this->sp != 0)
        {
            memcpy(dst, this->values, this->sp * 4);
            memcpy(dst2, this->tags, this->sp * 4);
        }
        if (this->tags != 0)
        {
            ::operator delete(this->tags);
        }
        if (this->values != 0)
        {
            ::operator delete(this->values);
        }
        this->values = dst;
        this->tags = dst2;
    }
    if (this->sp >= 0)
    {
        this->SetCellType(tag, this->sp);
        this->sp++;
    }
}

// From src/Scripting/0x00A2D4E0_CVirtualMachineStack_CopyValue.cpp
// FUNCTION: 0x00A2D4E0
void CVirtualMachineStack::CopyValue(int tag, void *source, void *destination)
{
    void *pvVar1;
    if (tag == 5 || tag == 0x60)
    {
        *(ECBase::ECString **)destination = new ECBase::ECString(**(ECBase::ECString **)source);
        return;
    }
    else if ((unsigned)(tag - 0x10) <= 9)
    {
        CVirtualMachineCmdImplementer *impl = this->owner->implementer;
        pvVar1 = impl->CopyGameDefinedStructure(tag - 0x10, *(void **)source);
    }
    else
    {
        if ((tag >= 0x40 && tag <= 0x59) || tag == 0x44)
        {
            void *sa = new ScriptArray(*(*(ScriptArray **)source));
            *(void **)destination = sa;
            return;
        }
        void *v = *(void **)source;
        *(void **)destination = v;
        return;
    }
    *(void **)destination = pvVar1;
}

// From src/Scripting/0x00A2D610_CVirtualMachineStack_CopyCellValue.cpp
// FUNCTION: 0x00A2D610
void CVirtualMachineStack::CopyCellValue(int sourceIndex, int destIndex, void *sourceStack)
{
    if (sourceStack == 0)
    {
        sourceStack = this;
    }
    CVirtualMachineStack *src = (CVirtualMachineStack *)sourceStack;
    CopyValue(src->tags[sourceIndex], src->values + sourceIndex, this->values + destIndex);
}

// FUNCTION: 0x00A2EC20
int CVirtualMachineStack::WriteArrayElement(int valueIndex, int arrayIndex, unsigned int element, int unused)
{
    CVirtualMachine *vm;
    if (valueIndex >= 0 && arrayIndex >= 0 && (vm = owner) != 0 && arrayIndex != sp)
    {
        if (element <= 0x400)
        {
            const int *savedValues = values;
            ScriptArray *array = reinterpret_cast<ScriptArray *>(savedValues[arrayIndex]);
            int valueType = tags[valueIndex];
            int elementType = ScriptArray::ElementType(tags[arrayIndex]);
            if (valueType == elementType)
            {
                return WriteTypedArrayElement(this, array, elementType, savedValues, vm, valueIndex, element);
            }
        }
        else
        {
            return 0;
        }
    }
    return 1;
}

// From src/Scripting/0x00A2F260_CVirtualMachineStack_FreeCellValue.cpp
// FUNCTION: 0x00A2F260
void CVirtualMachineStack::FreeCellValue(int type, void **cell)
{
    if (type == 5 || type == 0x60)
    {
        void *p = *cell;
        if (p != 0)
        {
            delete (ECBase::ECString *)p;
            *cell = 0;
        }
    }
    else
    {
        if ((unsigned)(type - 0x10) <= 9)
        {
            if (*cell != 0)
            {
                CVirtualMachineCmdImplementer *impl = this->owner->implementer;
                impl->DestroyGameDefinedStructure(type - 0x10, *cell);
            }
            *cell = 0;
            return;
        }
        if ((type >= 0x40 && type <= 0x59) || type == 0x44)
        {
            if (*cell != 0)
            {
                ScriptArray::Delete((ScriptArray *)*cell);
            }
            *cell = 0;
            return;
        }
    }
}

// From src/Scripting/0x00A2F300_CVirtualMachineStack_ClearCell.cpp
// FUNCTION: 0x00A2F300
void CVirtualMachineStack::ClearCell(int index)
{
    FreeCellValue(this->tags[index], (void **)(this->values + index));
    this->tags[index] = 0;
}

// From src/Scripting/0x00A2F330_CVirtualMachineStack_Clear.cpp
// FUNCTION: 0x00A2F330
void CVirtualMachineStack::Clear()
{
    if (this->tags != 0 && this->values != 0)
    {
        int index = this->sp;
        while (index = index - 1, index >= 0)
        {
            this->ClearCell(index);
        }
    }
    this->bp = 0;
    this->sp = 0;
    this->capacity = 0;
    if (this->tags != 0)
    {
        Free(this->tags);
        this->tags = 0;
    }
    if (this->values != 0)
    {
        Free(this->values);
        this->values = 0;
    }
}

// From src/Scripting/0x00A2F390_CVirtualMachineStack_Truncate.cpp
// FUNCTION: 0x00A2F390
void CVirtualMachineStack::Truncate(int count)
{
    int top = this->sp;
    if (count < top)
    {
        int i = top - 1;
        while (i >= count)
        {
            ClearCell(i);
            i = i - 1;
        }
        this->sp = count;
    }
}

// From src/Scripting/0x00A2F7F0_CVirtualMachineStack_CopyCell.cpp
// FUNCTION: 0x00A2F7F0
void CVirtualMachineStack::CopyCell(int sourceCell, int destinationCell)
{
    if (sourceCell >= 0 && destinationCell >= 0 && this->owner != 0)
    {
        if (destinationCell == this->sp)
        {
            this->PushCell(this->tags[sourceCell]);
        }
        this->ClearCell(destinationCell);
        this->tags[destinationCell] = this->tags[sourceCell];
        this->CopyCellValue(sourceCell, destinationCell, 0);
    }
}

// From src/Scripting/0x00A2F840_CVirtualMachineStack_ReadArrayElement.cpp
// FUNCTION: 0x00A2F840
int CVirtualMachineStack::ReadArrayElement(int arrayCell, int destinationCell, unsigned int elementIndex,
                                           int sizeInCells)
{
    if (arrayCell >= 0 && destinationCell >= 0 && owner != 0)
    {
        ScriptArray *arr = (ScriptArray *)values[arrayCell];
        int elemType = ScriptArray::ElementType(tags[arrayCell]);
        if (destinationCell == sp)
            PushCell(elemType);
        ClearCell(destinationCell);
        SetCellType(elemType, destinationCell);
        int destType = tags[destinationCell];
        if (elementIndex <= 0x400)
        {
            if (elemType == destType)
            {
                switch (destType)
                {
                case 3: {
                    ScriptArray::IntArray *v = arr->GetIntVector();
                    if (v && elementIndex < v->size())
                        values[destinationCell] = *(int *)v->At(elementIndex);
                    break;
                }
                case 4: {
                    ScriptArray::FloatArray *v = arr->GetFloatVector();
                    if (v && elementIndex < v->size())
                        ((float *)values)[destinationCell] = *(float *)v->At(elementIndex);
                    break;
                }
                case 6: {
                    ScriptArray::ObjectArray *v = arr->GetObjectVector();
                    if (v && elementIndex < v->size())
                        values[destinationCell] = *(unsigned int *)v->At(elementIndex);
                    break;
                }
                case 5: {
                    ScriptArray::StringArray *v = arr->GetStringVector();
                    if (v && elementIndex < v->size())
                    {
                        ECBase::PoolString *s = new ECBase::PoolString(**(ECBase::PoolString **)v->At(elementIndex));
                        ((ECBase::PoolString **)values)[destinationCell] = s;
                        break;
                    }
                    ((ECBase::ECString **)values)[destinationCell] = new ECBase::ECString("");
                    return 1;
                }
                case 0x60: {
                    ScriptArray::ResourceArray *v = arr->GetResourceVector();
                    if (v && elementIndex < v->size())
                    {
                        ((ECBase::PoolString **)values)[destinationCell] =
                            new ScriptStrings::ResourceString_FUN_0069BBD0(**(ECBase::ECString **)v->At(elementIndex));
                        break;
                    }
                    ((ECBase::ECString **)values)[destinationCell] = new ECBase::ECString("");
                    break;
                }
                case 0x10:
                case 0x11:
                case 0x12:
                case 0x13:
                case 0x14:
                case 0x15:
                case 0x16:
                case 0x17:
                case 0x18:
                case 0x19: {
                    ScriptArray::StructureArray *v = arr->GetStructureVector();
                    if (v)
                    {
                        int val = 0;
                        if (elementIndex < v->size())
                        {
                            CVirtualMachineCmdImplementer *impl = owner->implementer;
                            typedef void *(__thiscall * CopyStructure)(CVirtualMachineCmdImplementer *, int, void *);
                            CopyStructure *copy = *(CopyStructure **)impl + 8;
                            val =
                                (int)(*copy)(impl, destType - 0x10,
                                             *(void **)((ScriptArray::StructureArray *volatile &)v)->At(elementIndex));
                        }
                        ((volatile int *)values)[destinationCell] = val;
                    }
                    break;
                }
                }
            }
        }
        else
            return 0;
    }
    return 1;
}

// From src/Scripting/0x00A2FB90_CVirtualMachineStack_SaveStack.cpp
// FUNCTION: 0x00A2FB90
void CVirtualMachineStack::SaveStack(CVirtualMachineStack *param_1, int param_2, int param_3)
{
    unsigned int uVar2;
    int *piVar3;
    int iVar1;

    this->Clear();
    param_2 = param_2 >> 2;
    param_3 = param_3 >> 2;
    this->tags = 0;
    this->values = 0;
    this->capacity = 0;
    this->bp = 0;
    this->sp = 0;
    if (param_2 == 0 && param_3 == 0)
    {
        param_3 = param_1->bp;
        param_2 = param_1->sp - param_3;
    }
    if (param_3 > 0x10000)
    {
        param_3 = 0x10000;
    }
    else if (param_3 < 0)
    {
        param_3 = 0;
    }
    iVar1 = param_1->bp;
    if (iVar1 < param_3)
    {
        param_3 = iVar1;
    }
    if (param_2 > 0x10000)
    {
        param_2 = 0x10000;
    }
    else if (param_2 < 0)
    {
        param_2 = 0;
    }
    if (iVar1 < param_3)
    {
        param_3 = iVar1;
    }
    int total = param_2;
    total += param_3;
    if (total != 0)
    {
        int cap = total + 0x10;
        this->tags = new int[cap];
        this->values = new int[cap];
        this->capacity = cap;
        this->sp = total;
        this->bp = param_3;
        memcpy(this->tags + param_3, (void *)((int)param_1->tags + (param_1->sp - param_2) * 4), param_2 * 4);
        memcpy(this->tags, (void *)((int)param_1->tags + (param_1->bp - param_3) * 4), param_3 * 4);
        int index = 0;
        if (0 < param_3)
        {
            do
            {
                this->CopyCellValue((param_1->bp - param_3) + index, index, param_1);
                index = index + 1;
            } while (index < param_3);
        }
        param_3 = 0;
        if (0 < param_2)
        {
            do
            {
                this->CopyCellValue((param_1->sp - param_2) + param_3, this->bp + param_3, param_1);
                param_3 = param_3 + 1;
            } while (param_3 < param_2);
        }
    }
}

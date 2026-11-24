#include "ScriptArray.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "CVirtualMachineCmdImplementer.h"
#include "CVirtualMachineStack.h"

// out of line in the exe: one folded size (0x0067D390) and each element type's At
template<> std::vector<int>::size_type std::vector<int>::size() const;
template<> std::vector<float>::size_type std::vector<float>::size() const;
template<> std::vector<unsigned int>::size_type std::vector<unsigned int>::size() const;
template<> std::vector<ECBase::PoolString*>::size_type std::vector<ECBase::PoolString*>::size() const;
template<> std::vector<ECBase::ECString*>::size_type std::vector<ECBase::ECString*>::size() const;
template<> std::vector<void*>::size_type std::vector<void*>::size() const;
template<> void* ECBase::ECDynArray<int>::At(unsigned int n);                   // 0x005B74E0
template<> void* ECBase::ECDynArray<float>::At(unsigned int n);                 // 0x0052E7E0
template<> void* ECBase::ECDynArray<unsigned int>::At(unsigned int n);          // 0x005C1770
template<> void* ECBase::ECDynArray<ECBase::PoolString*>::At(unsigned int n);   // 0x00A2DAB0
template<> void* ECBase::ECDynArray<ECBase::ECString*>::At(unsigned int n);     // 0x00A2DAE0
template<> void* ECBase::ECDynArray<void*>::At(unsigned int n);

// The resource cell's string, built from the array's resource name (0x0069BBD0: the pool string's copy, out of line;
// its class is not known yet).
namespace ScriptStrings {
class ResourceString_FUN_0069BBD0 : public ECBase::PoolString {
public:
    ResourceString_FUN_0069BBD0(const ECBase::ECString&);
};
}

class CVirtualMachine { public: char pad[0x1968]; CVirtualMachineCmdImplementer* implementer; };

// FUNCTION: 0x00A2F840
int CVirtualMachineStack::ReadArrayElement(int arrayCell, int destinationCell, unsigned int elementIndex, int sizeInCells)
{
 if (arrayCell >= 0 && destinationCell >= 0 && owner != 0) {
  ScriptArray* arr = (ScriptArray*)values[arrayCell];
  int elemType = ScriptArray::ElementType(tags[arrayCell]);
  if (destinationCell == sp) PushCell(elemType);
  ClearCell(destinationCell);
  SetCellType(elemType, destinationCell);
  int destType = tags[destinationCell];
  if (elementIndex <= 0x400) {
   if (elemType == destType) {
    switch(destType) {
    case 3: {
     ScriptArray::IntArray* v = arr->GetIntVector();
     if (v && elementIndex < v->size()) values[destinationCell] = *(int*)v->At(elementIndex);
     break;
    }
    case 4: {
     ScriptArray::FloatArray* v = arr->GetFloatVector();
     if (v && elementIndex < v->size()) ((float*)values)[destinationCell] = *(float*)v->At(elementIndex);
     break;
    }
    case 6: {
     ScriptArray::ObjectArray* v = arr->GetObjectVector();
     if (v && elementIndex < v->size()) values[destinationCell] = *(unsigned int*)v->At(elementIndex);
     break;
    }
    case 5: {
     ScriptArray::StringArray* v = arr->GetStringVector();
     if (v && elementIndex < v->size()) {
      ECBase::PoolString* s = new ECBase::PoolString(**(ECBase::PoolString**)v->At(elementIndex));
      ((ECBase::PoolString**)values)[destinationCell] = s;
      break;
     }
     ((ECBase::ECString**)values)[destinationCell] = new ECBase::ECString("");
     return 1;
    }
    case 0x60: {
     ScriptArray::ResourceArray* v = arr->GetResourceVector();
     if (v && elementIndex < v->size()) {
      ((ECBase::PoolString**)values)[destinationCell] = new ScriptStrings::ResourceString_FUN_0069BBD0(**(ECBase::ECString**)v->At(elementIndex));
      break;
     }
     ((ECBase::ECString**)values)[destinationCell] = new ECBase::ECString("");
     break;
    }
    case 0x10: case 0x11: case 0x12: case 0x13: case 0x14:
    case 0x15: case 0x16: case 0x17: case 0x18: case 0x19: {
     ScriptArray::StructureArray* v = arr->GetStructureVector();
     if (v) {
      int val = 0;
      if (elementIndex < v->size()) {
       CVirtualMachineCmdImplementer* impl = owner->implementer;
       typedef void* (__thiscall *CopyStructure)(CVirtualMachineCmdImplementer*, int, void*);
       CopyStructure* copy = *(CopyStructure**)impl + 8;
       val = (int)(*copy)(impl, destType - 0x10, *(void**)((ScriptArray::StructureArray* volatile&)v)->At(elementIndex));
      }
      ((volatile int*)values)[destinationCell] = val;
     }
     break;
    }
    }
   }
  } else return 0;
 }
 return 1;
}

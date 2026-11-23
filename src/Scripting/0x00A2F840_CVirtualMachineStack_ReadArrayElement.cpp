#include "ECBase/ECString.h"
#include <vector>
// Isolate the auxiliary vector declaration in the standalone array header.
#define _interlockedbittestandset _intrin_bittestandset
#define _interlockedbittestandreset _intrin_bittestandreset
#define vector ScriptArrayHeaderVector
#include "ScriptArray.h"
#undef vector
#undef _interlockedbittestandreset
#undef _interlockedbittestandset
namespace std {
template<> class vector<unsigned int> { public: unsigned int size() const; };
}
// The game supplies narrow-text and resource-string constructor overloads.
// Inherit the verified storage without adding fields.
namespace ScriptStrings {
class NarrowString_FUN_004C4140 : public ECBase::PoolString {
public:
 NarrowString_FUN_004C4140(const char*);
};
class ResourceString_FUN_0069BBD0 : public ECBase::PoolString {
public:
 ResourceString_FUN_0069BBD0(const ECBase::ECString&);
};
}
namespace ECBase {
template<class T> class ECDynArray { public: void* At(unsigned int); };
}
class Core { public: template<class T> T* VectorAt(unsigned int); };
#include "CVirtualMachineCmdImplementer.h"
class CVirtualMachine { public: char pad[0x1968]; CVirtualMachineCmdImplementer* implementer; };
class CVirtualMachineStack {
public:
 int sp, unk04, capacity; int* tags; int* values; CVirtualMachine* owner;
 void PushCell(int); void ClearCell(int); void SetCellType(int,int);
 int ReadArrayElement(int,int,unsigned int,int);
};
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
     ECBase::ECDynArray<int>* v = (ECBase::ECDynArray<int>*)arr->GetIntVector();
     if (v && elementIndex < ((std::vector<unsigned int>*)v)->size()) values[destinationCell] = *(int*)v->At(elementIndex);
     break;
    }
    case 4: {
     ECBase::ECDynArray<float>* v = (ECBase::ECDynArray<float>*)arr->GetFloatVector();
     if (v && elementIndex < ((std::vector<unsigned int>*)v)->size()) ((float*)values)[destinationCell] = *(float*)v->At(elementIndex);
     break;
    }
    case 6: {
     Core* v = (Core*)arr->GetObjectVector();
     if (v && elementIndex < ((std::vector<unsigned int>*)v)->size()) values[destinationCell] = *v->VectorAt<int>(elementIndex);
     break;
    }
    case 5: {
     ECBase::ECDynArray<ECBase::PoolString*>* v = (ECBase::ECDynArray<ECBase::PoolString*>*)arr->GetStringVector();
     if (v && elementIndex < ((std::vector<unsigned int>*)v)->size()) {
      ECBase::PoolString* s = new ECBase::PoolString(**(ECBase::PoolString**)v->At(elementIndex));
      ((ECBase::PoolString**)values)[destinationCell] = s;
      break;
     }
     ((ECBase::PoolString**)values)[destinationCell] = new ScriptStrings::NarrowString_FUN_004C4140("");
     return 1;
    }
    case 0x60: {
     ECBase::ECDynArray<ECBase::ECString*>* v = (ECBase::ECDynArray<ECBase::ECString*>*)arr->GetResourceVector();
     if (v && elementIndex < ((std::vector<unsigned int>*)v)->size()) {
      ((ECBase::PoolString**)values)[destinationCell] = new ScriptStrings::ResourceString_FUN_0069BBD0(**(ECBase::ECString**)v->At(elementIndex));
      break;
     }
     ((ECBase::PoolString**)values)[destinationCell] = new ScriptStrings::NarrowString_FUN_004C4140("");
     break;
    }
    case 0x10: case 0x11: case 0x12: case 0x13: case 0x14:
    case 0x15: case 0x16: case 0x17: case 0x18: case 0x19: {
     ECBase::ECDynArray<void*>* v = (ECBase::ECDynArray<void*>*)arr->GetStructureVector();
     if (v) {
      int val = 0;
      if (elementIndex < ((std::vector<unsigned int>*)v)->size()) {
       CVirtualMachineCmdImplementer* impl = owner->implementer;
       typedef void* (__thiscall *CopyStructure)(CVirtualMachineCmdImplementer*, int, void*);
       CopyStructure* copy = *(CopyStructure**)impl + 8;
       val = (int)(*copy)(impl, destType - 0x10, *(void**)((ECBase::ECDynArray<void*>* volatile&)v)->At(elementIndex));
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



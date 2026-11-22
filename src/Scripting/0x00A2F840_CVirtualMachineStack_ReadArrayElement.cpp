#include "ScriptArray.h"
namespace ECBase { class ECString; }
namespace std {
template<> class vector<unsigned int> { public: unsigned int size() const; };
class wstring { public: int pad[7]; wstring(const wstring&); wstring(const char*); wstring(const ECBase::ECString&); };
}
namespace ECBase {
class ECString : public std::wstring {};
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
     ECBase::ECDynArray<std::wstring*>* v = (ECBase::ECDynArray<std::wstring*>*)arr->GetStringVector();
     if (v && elementIndex < ((std::vector<unsigned int>*)v)->size()) {
      std::wstring* s = new std::wstring(**(std::wstring**)v->At(elementIndex));
      ((std::wstring**)values)[destinationCell] = s;
      break;
     }
     ((std::wstring**)values)[destinationCell] = new std::wstring("");
     return 1;
    }
    case 0x60: {
     ECBase::ECDynArray<ECBase::ECString*>* v = (ECBase::ECDynArray<ECBase::ECString*>*)arr->GetResourceVector();
     if (v && elementIndex < ((std::vector<unsigned int>*)v)->size()) {
      ((std::wstring**)values)[destinationCell] = new std::wstring(**(ECBase::ECString**)v->At(elementIndex));
      break;
     }
     ((std::wstring**)values)[destinationCell] = new std::wstring("");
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



extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
#include "ScriptVariableKey.h"
namespace std {
template<class A, class B> struct pair { A first; B second; };
template<> class vector<void*> {
public:
 int unk0; void** first; void** last; void** capacity;
 void _Tidy() throw();
};
template<> class vector<pair<unsigned,unsigned> > {
public:
 int unk0; pair<unsigned,unsigned>* first; pair<unsigned,unsigned>* last; pair<unsigned,unsigned>* capacity;
 void push_back(const pair<unsigned,unsigned>&);
 ~vector() { ((vector<void*>*)this)->_Tidy(); }
};
}
struct ScriptVariable {
 ScriptVariableNames* table; unsigned mode; unsigned type; unsigned value; unsigned saved;
};
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
 static T s_default;
 ECDynArray(unsigned count);
 unsigned GetSize();
 bool IsEmpty();
 __forceinline unsigned Size() const { if (this->first == 0) return 0; return unsigned(this->last-this->first); }
 __forceinline T& Get(unsigned i) { if (i < Size()) { if (sizeof(T)==20) _ReadWriteBarrier(); return this->first[i]; } return s_default; }
};
}
namespace Gff4 {
struct BlockRef {
 void* a; int unk4; int offset;
 BlockRef GetStructListField(unsigned id);
 BlockRef GetStructListElement(unsigned index);
 unsigned GetListCount();
 void ResizeList(unsigned count);
 unsigned char GetUInt8(unsigned id, unsigned char* def);
 ECBase::ECString GetStringById(unsigned id, unsigned* def);
 void SetUInt8(unsigned id, void* value);
 void SetStringById(unsigned id, const ECBase::ECString* value);
};
}
class ScriptVariableTable {
public:
 ECBase::ECDynArray<ScriptVariable> byType[13];
 void WriteToSaveFixedList(Gff4::BlockRef* saveStruct);
 void AddValueField(const void*, void*);
};
// FUNCTION: 0x00704BA0
void ScriptVariableTable::WriteToSaveFixedList(Gff4::BlockRef* saveStruct)
{
 if (saveStruct->a) {
  Gff4::BlockRef list = saveStruct->GetStructListField(0x4268);
  if (list.a) {
   ScriptVariable key; key.table = 0;
   Gff4::BlockRef elem = {0,0,0};
   ECBase::ECDynArray<std::pair<unsigned,unsigned> > missing(0);
   unsigned slot = 0;
   ECBase::ECDynArray<ScriptVariable>* cell = byType;
   do {
    unsigned idx = 0;
    unsigned j = 0;
    if (cell->GetSize() > 0) {
     do {
      j = 0;
      key = cell->Get(idx);
      if ((unsigned char)key.saved) {
       const unsigned count = list.GetListCount();

       if (count) for (; j < count; ++j) {
         elem = list.GetStructListElement(j);
         unsigned char def8;
         unsigned def32;
         if (elem.a && elem.GetUInt8(0x426a, &(def8 = 0)) == (unsigned char)key.type &&
          ((ScriptVariableKey*)&key)->NameEquals_wstring(&elem.GetStringById(0x4269, &(def32 = 0)))) {
          AddValueField(&key, &elem);
          goto nextVariable;
         }
       }
       {
        std::pair<unsigned,unsigned> p; p.first=slot; p.second=idx;
        missing.push_back(p);
       }
      }
nextVariable:
      ++idx;
     } while (idx < cell->GetSize());
    }
    ++slot; ++cell;
   } while (slot < 13);
   if (!missing.IsEmpty()) {
    unsigned base = list.GetListCount();
    unsigned extra = missing.Size();
    list.ResizeList(base+extra);
    for (unsigned i=0; i<extra; ++i) {
     std::pair<unsigned,unsigned> p = missing.Get(i);
     key = byType[p.first].Get(p.second);
     elem = list.GetStructListElement(base+i);
     elem.SetUInt8(0x426a, &key.type);
     elem.SetStringById(0x4269, &((ScriptVariableKey*)&key)->GetName());
     AddValueField(&key, &elem);
    }
   }
  }
 }
}

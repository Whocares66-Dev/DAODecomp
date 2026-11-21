void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> struct vector {
 int pad; T* first; T* last; T* end;
 unsigned size();
 struct iterator { vector* owner; T* ptr; };
 iterator insert(iterator where, const T& value);
 unsigned count() const { return first == 0 ? 0 : last-first; }
 unsigned capacity() const { return first == 0 ? 0 : end-first; }
 __forceinline void push_back(const T& value, T saved) {
  if (count() < capacity()) { T* dest=last; *dest = saved; last=dest+1; }
  else { iterator it; it.ptr=last; it.owner=this; if(first>it.ptr) _invalid_parameter_noinfo(); insert(it,value); }
 }
};
}
namespace ECBase {
template<class T> struct ECDynArray : std::vector<T> {
 static T s_default;
 __forceinline T& operator[](unsigned i) {
  if(i < this->count()) { if(!(i < this->count())) _invalid_parameter_noinfo(); return this->first[i]; }
  return s_default;
 }
};
}
namespace SmartData {
struct NoMemberLookup; struct IndexedPointerMemberLookup;
template<class T, class L=NoMemberLookup> class Attribute {
public:
 virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
 virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
 virtual void vf20(); virtual void NotifyObservers();
 int pad[6];
 T Get(); T* GetAddress_0xC();
 template<class U> __forceinline void Append(U value) {
  U saved=value; T* array=GetAddress_0xC(); array->push_back(value,saved); NotifyObservers();
 }
};
}
class CodexEntry {
public: int pad0[0x100/4]; CodexEntry(void* entryName,void* text);
};
class CodexGroup {
public:
 int pad0[0x9c/4];
 SmartData::Attribute<ECBase::ECDynArray<CodexEntry*>,SmartData::IndexedPointerMemberLookup> list;
 SmartData::Attribute<int> groupId;
};
class Journal {
public:
 int pad0[0xbc/4];
 SmartData::Attribute<ECBase::ECDynArray<CodexGroup*>,SmartData::IndexedPointerMemberLookup> codexGroups;
 void AddCodexEntry(int groupId,void* entryName,void* text);
};
// FUNCTION: 0x006F4150
void Journal::AddCodexEntry(int groupId,void* entryName,void* text) {
 ECBase::ECDynArray<CodexGroup*>* groups=codexGroups.GetAddress_0xC();
 for(unsigned i=0;i<groups->size();++i) {
  if((*groups)[i]->groupId.Get()==groupId) {
   CodexGroup* g=(*groups)[i];
   if(g) {
    CodexEntry* entry=new CodexEntry(entryName,text);
    g->list.Append(entry);
   }
   break;
  }
 }
}

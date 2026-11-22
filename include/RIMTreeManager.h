#pragma once
#include <intrin.h>
#include <new>
extern "C" void __cdecl _invalid_parameter_noinfo();
class RIMTree;
class RIMTreeManager;
namespace ECBase { template<class T> class ECDynArray; }
namespace std {
class wstring { public: int proxy; union { wchar_t chars[8]; wchar_t* ptr; } buffer; unsigned size, capacity; wstring(); wstring(const wstring&); ~wstring(); };
template<class T> struct vector {
 int pad; T* first; T* last; T* end;
 vector(unsigned int count = 0); void _Tidy() throw(); ~vector() { _Tidy(); }
 bool empty();
 __forceinline unsigned size() { if (!first) return 0; return last-first; } __forceinline unsigned size() const { if (!first) return 0; return last-first; }
 __forceinline T& checkedAt(unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
 __forceinline T& at(unsigned i) { if (i < size()) return checkedAt(i); return ECBase::ECDynArray<T>::s_default; }
 __forceinline T& operator[](unsigned i) { if (i < size()) return first[i]; return ECBase::ECDynArray<T>::s_default; }
 void push_back(const T&); void push_back(void*); void DeleteAll(bool); struct iterator { vector* owner; T* ptr; }; iterator insert(iterator, const T&); __forceinline unsigned capacity() const { return first == 0 ? 0 : end-first; } __forceinline T* fill(T* p, const T& v) { *p=v; return p+1; } __forceinline iterator finish() { T* p=last; if(first>p) _invalid_parameter_noinfo(); iterator it={this,p}; return it; } __forceinline void push_back_inline(const T& v) { if(((const vector*)this)->size() < capacity()) last=fill(last,v); else insert(finish(),v); }
 template<class U> unsigned char VectorContains(U*); void Clear(bool);
};
}
namespace Core { struct Vector { template<class T> void VectorRemoveValue(T*); template<class T> void VectorRemoveValue(T); template<class T> int VectorIndexOf(T*); }; }
namespace Messages {
class IObservable { public: virtual ~IObservable() {} virtual void AddObserver(void*)=0; virtual void RemoveObserver(void*)=0; virtual void NotifyObservers(void*)=0; };
class Observable : public IObservable { public: Observable() { observers=0; } virtual ~Observable(); virtual void AddObserver(void*); virtual void RemoveObserver(void*); virtual void NotifyObservers(void*); int observers; };
struct ClassInfo { void* name; ClassInfo* parent; };
class Message { public: Message(); virtual void* GetType(); virtual void* Clone(); virtual void* InitType(); virtual void vf0C(); virtual ~Message(); virtual void Read_UInt(void*); static ClassInfo s_classInfo; };
class GameMessage : public Message { public: static ClassInfo s_classInfo; };
}
class RimLoadedMessage : public Messages::GameMessage { public: RimLoadedMessage(const std::wstring&); virtual ~RimLoadedMessage(); char data[0x1c]; };
class RimUnloadedMessage : public Messages::GameMessage { public: RimUnloadedMessage(const std::wstring&); virtual ~RimUnloadedMessage(); std::wstring name; };
namespace ECBase {
class ECString : public std::wstring { public: bool EqualsNoCase(ECString*); };
template<class T> class ECDynArray : public std::vector<T> { public:
 static T s_default;
 ECDynArray() : std::vector<T>(0) {}
 __forceinline unsigned size() const { if (!this->first) return 0; return this->last-this->first; }
 __forceinline unsigned count() const { return this->first == 0 ? 0 : this->last-this->first; }
 __forceinline T& checked(unsigned i) { if (!(i < count())) _invalid_parameter_noinfo(); return this->first[i]; }
 __forceinline T& operator[](unsigned i) { if (i < count()) return checked(i); return s_default; }
 void Clear(bool); void DeleteAll(bool);
 template<class U> bool VectorContains(U*);
 void push_back(void*);
};
}
template<> unsigned std::vector<ECBase::ECString>::size() const;
template<> __forceinline unsigned ECBase::ECDynArray<ECBase::ECString>::size() const { return std::vector<ECBase::ECString>::size(); }
namespace Gff4 { class Field; class TemplateRecord; class TemplateView { public: void* image; unsigned imageSize; TemplateRecord* record; Field* fields; Field* FindFieldById(unsigned); }; class StructReader { public: void* image; unsigned imageSize, typeIndex; void* dataPtr; TemplateView GetTemplateView(); StructReader GetStructField(Field*); std::wstring ReadWStringById(unsigned, const std::wstring&); }; }
class RIMTree { public: ECBase::ECString name; char pad1C[0x3c]; RIMTree* parent; char pad5C[0x20]; RIMTree(RIMTreeManager*); ~RIMTree(); RIMTree* FindNode(void*); bool UpdateUnload(); bool Load(); bool AreAllRimsLoaded(); ECBase::ECDynArray<ECBase::ECString>* GetAddress_0x48(); static std::wstring __cdecl MakeRimFileName(const std::wstring&); void CollectDescendants(std::vector<RIMTree*>*); void ReadFromStruct(Gff4::StructReader*, RIMTree*, const std::wstring*); };
class RIMTreeManager : public Messages::Observable { public:
 RIMTreeManager(); virtual ~RIMTreeManager(); void Clear(); void SendRimLoaded(void*); void SendRimUnloaded(const std::wstring&); bool IsLoaded(unsigned); bool IsLoading(unsigned); RIMTree* FindNode(void*); bool Update(float); bool Unload(RIMTree*); void RequestLoad(RIMTree*); bool ReadTree(Gff4::StructReader*,const std::wstring*);
 __forceinline void RegisterTree(RIMTree* tree, const std::wstring* parentName) { if (!parentName) rootTree=tree; else childTrees.push_back(tree); }
 RIMTree* rootTree; std::vector<RIMTree*> loadedTrees, loadingTrees, queuedTrees, unloadingTrees; float unloadTimer; std::vector<RIMTree*> childTrees;
};








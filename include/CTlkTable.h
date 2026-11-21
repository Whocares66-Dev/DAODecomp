#pragma once
#define wstring VCWString
#define vector VCVector
#include <vector>
#undef vector
#undef wstring
#include <windows.h>
#undef GetClassInfo
#undef RegisterClass
#define STDWSTRING_GS_BUFFER
#include <LocString.h>
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> class vector {
public:
    int proxy;
    T* first;
    T* last;
    T* end;
    vector(unsigned);
    vector(const vector&);
    void _Tidy();
    ~vector() { _Tidy(); }
    void push_back(const T&);
    void push_back(void*);
    void insert(volatile void*, vector*, T*, void*);
    typedef _Vector_iterator<T, allocator<T> > iterator;
    __forceinline iterator begin() { return iterator(first, (const _Container_base*)this); }
    iterator erase(iterator firstIter, iterator lastIter) {
        if (firstIter != lastIter) {
            T* next = stdext::unchecked_copy(lastIter._Myptr, last, firstIter._Myptr);
            for (T* p = next; p != last; ++p) p->~T();
            last = next;
        }
        return firstIter;
    }
    __forceinline unsigned size() const { return first == 0 ? 0 : last - first; }
    __forceinline T& operator[](unsigned index) {
        if (!(index < size())) _invalid_parameter_noinfo();
        return first[index];
    }
    __forceinline unsigned Size() const { return size(); }
    __forceinline T& At(unsigned index, T& fallback) { return index < Size() ? (*this)[index] : fallback; }
};
}
namespace ECBase {
class ECString : public std::wstring { public: ECString* Assign(const wchar_t*); bool operator==(const ECString&); };
template<class T> struct ECDynArray { ECDynArray(unsigned n):storage(n){} ECDynArray(const ECDynArray& o):storage(o.storage){} std::vector<T> storage; __forceinline unsigned Size() const { return storage.size(); } __forceinline T& At(unsigned i,T& fallback) { return i<Size()?storage[i]:fallback; } };
}
class Stub { public: Stub(); void ClearDword_0x0(); void* GetAddress_0xC(); };
class Resources { public: int value; Resources() { ((Stub*)this)->ClearDword_0x0(); } Resources(const Resources&); ~Resources(){Release();} void Release(); int State(); void* Data(); int Size(); Resources& operator=(const Resources&); static Resources Find(const std::wstring&,unsigned); };
class TlkFile { public: void* data; int size; ECBase::ECString fileName; TlkFile(std::wstring); void* FindString(unsigned); TlkFile* Create(std::wstring); };
namespace Messages {
struct ClassNode { int unk0; void* parent; };
class MessageReceiver { public: virtual void* GetClassInfo(); virtual void* Clone()=0; virtual void RegisterClass(); virtual void RegisterMessageHandlers(); virtual ~MessageReceiver(); int unk4; static ClassNode s_classInfo; };
class Observer { public: virtual void OnNotify(void*)=0; virtual void OnNotifierDestroyed(void*); virtual ~Observer(); int observed[4]; };
class MessageObserver : public MessageReceiver, public Observer { public: MessageObserver(); MessageObserver(const MessageObserver&); virtual void* GetClassInfo(); virtual void* Clone(); virtual void RegisterClass(); virtual ~MessageObserver(); virtual void OnNotify(void*); static ClassNode s_classInfo; struct GetClassInfo { static int s_guard; }; };
class Message { public: static ClassNode s_classInfo; };
class GameMessage { public: static ClassNode s_classInfo; struct GetType { static int s_guard; }; };
class MessageRegistry { public: void Register(void*,void*,void*); };
namespace Private {
class MessageHandler { public: virtual ~MessageHandler() {} virtual bool Handle(void*,void*) = 0; };
template<class C,class M,bool (C::*F)(const M&)> class MemberFunctionMessageHandler : public MessageHandler { public: virtual bool Handle(void*,void*); void (C::*fn)(void*); MemberFunctionMessageHandler(void (C::*f)(void*)):fn(f){} };
}
}
class RimLoadedMessage { public: static Messages::ClassNode s_classInfo; struct GetType { static int s_guard; }; };
class RimUnloadedMessage { public: static Messages::ClassNode s_classInfo; struct GetType { static int s_guard; }; };
class MessageRegistry { public: static MessageRegistry* Get(); void Register(void*,void*,void*); };
class CTlkTable : public Messages::MessageObserver {
public:
 struct TlkEntry { TlkFile* file; Resources res; union { bool female; unsigned char flag; }; };
 struct ClassNode { int unk0; void* parent; }; struct GetClassInfo { static int s_guard; }; static ClassNode s_classInfo; static TlkEntry s_defaultEntry;
 CTlkTable(); CTlkTable(const CTlkTable&); virtual void* GetClassInfo(); virtual void* Clone(); virtual void RegisterClass(); virtual void RegisterMessageHandlers(); virtual ~CTlkTable();
 bool GetString(unsigned,ECBase::ECString*,int); bool UnloadFile(const ECBase::ECString&); bool UnloadFile(void*);
 void HandleMessage_RimUnloadedMessage(void*); void RegisterHandler_RimUnloadedMessage(); bool HandleMessage(const RimLoadedMessage&); bool HandleMessage(const RimUnloadedMessage&); bool HandleMessage_RimLoadedMessage(void*); void RegisterHandler_RimLoadedMessage();
 bool LoadFile(const std::wstring&,const std::wstring&,bool); bool LoadTables(const std::wstring&); bool LoadTables(void*); static void CreateGlobal(); void SetGender(bool);
 template<class T> static void __thiscall EraseVectorElementAt(std::vector<T>&,unsigned);
 void EraseVectorElementAt(unsigned); void InsertVectorElementAt(TlkEntry*,unsigned);
 template<class T> static void __thiscall InsertVectorElementAt(std::vector<T>&,void*,unsigned);
 struct Vec { int proxy; volatile int first; volatile int last; TlkEntry* end; unsigned Size(){int b=first; if(!b)return 0; int bytes=last-b; return bytes/12;} };
 unsigned Size(){int b=(int)(TlkEntry* volatile&)entries.first; return b ? ((int)(TlkEntry* volatile&)entries.last-b)/12:0;}
 char unk1C; int unk20; std::vector<TlkEntry> entries;
};

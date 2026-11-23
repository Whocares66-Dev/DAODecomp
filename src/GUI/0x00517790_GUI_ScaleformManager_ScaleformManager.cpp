#include "GFxState.h"
#include "Messages/MessageReceiver.h"
#include <stddef.h>
namespace GMemory { void* __stdcall Alloc(unsigned); }

template<class T> class GPtr;
class GFxFileOpener; class GFxZlibSupport; class GFxJpegSupport;
class GFxLoader { public: int pad[3]; GFxLoader(const GPtr<GFxFileOpener>&,const GPtr<GFxZlibSupport>&,const GPtr<GFxJpegSupport>&); ~GFxLoader(); };
namespace std { class wstring { public: int proxy; union { int buf[4]; wchar_t* ptr; } bx; unsigned size,res; wstring(); wstring(const wchar_t*); ~wstring(); const wchar_t* c_str() const { const wchar_t* p=bx.ptr; if(res<8) p=(const wchar_t*)bx.buf; return p; } }; template<class T> class vector { public: int pad[4]; vector(unsigned); ~vector(); }; }
namespace GUI { class ScaleformAtlas { public: int pad[26]; ScaleformAtlas(); ~ScaleformAtlas(); }; }
// GuiMovieViewCache.h conflicts with ScaleformAtlas.h's std::wstring declaration.

class GFxJpegSupport : public GFxState {
public:
    void* operator new(size_t n) {
        void* p = GMemory::Alloc(n);
        if (p) {
            ((unsigned*)p)[1] = 0x56471e89;
            ((unsigned*)p)[2] = 0x9fe1234a;
        }
        return p;
    }
    void operator delete(void*);

    virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14();
    GFxJpegSupport();
};
class __declspec(novtable) GFxZlibSupportBase : public GFxState { public: GFxZlibSupportBase() : GFxState(0x1d) {} };
class GFxZlibSupport : public GFxZlibSupportBase {
public:
    void* operator new(size_t n) {
        void* p = GMemory::Alloc(n);
        if (p) {
            ((unsigned*)p)[1] = 0x56471e89;
            ((unsigned*)p)[2] = 0x9fe1234a;
        }
        return p;
    }
    void operator delete(void*);

    virtual void* vfunction2(int); virtual void FUN_0090CDE0(struct GFxStream*, unsigned char*, unsigned);
    GFxZlibSupport() {}
};
extern int DAT_00C3FAE8;
class __declspec(novtable) GFxFileOpenerBase : public GFxState { public: GFxFileOpenerBase() : GFxState(10) { DAT_00C3FAE8=0; } };
class GFxFileOpener : public GFxFileOpenerBase {
public:
    void* operator new(size_t n) {
        void* p = GMemory::Alloc(n);
        if (p) {
            ((unsigned*)p)[1] = 0x56471e89;
            ((unsigned*)p)[2] = 0x9fe1234a;
        }
        return p;
    }
    void operator delete(void*);

    virtual void* vfunction2(const char*); virtual __int64 vfunction3(const char*); virtual struct GFxFile* OpenFileChecked(const char*, struct GFxLog*);
    GFxFileOpener() {}
};

template<class T> class GPtr {
public:
    T* volatile p;
    GPtr(T* x) : p(x) {}
    GPtr(const GPtr& x) : p(x.p) {}
    operator void**() { return (void**)&p; }
    ~GPtr() {
        T* q=p;
        if(q) {
            void** ops = *(void***)((char*)q + 8);
            ((void (__fastcall*)(T*, int))ops[1])(q, 0);
        }
    }
};
class GFxResource;
class GFxMovieView;
class GuiMovie;
template<class T> class SmartPtr {
public:
    T* p;
    SmartPtr(T* x) : p(x) {}
    SmartPtr(const SmartPtr& x) : p(x.p) {}
    ~SmartPtr() { if(p) Release(); }
    void Release();
};
class GuiMovieDefCache {
public:
    int pad[11];
    GuiMovieDefCache(SmartPtr<GFxResource>);
    ~GuiMovieDefCache();
};
struct ViewPtr {
    GFxMovieView* p;
    ViewPtr(GFxMovieView* x) : p(x) {}
    ViewPtr(const ViewPtr& x) : p(x.p) {}
    ~ViewPtr() {
        if(p) {
            void** ops = *(void***)((char*)p + 8);
            ((void (__fastcall*)(GFxMovieView*,int))ops[1])(p,0);
        }
    }
};
class GuiMovieViewCache {
public:
    int pad[11];
    GuiMovieViewCache(ViewPtr);
    ~GuiMovieViewCache();
};
namespace std {
template<class T> class set {
public:
    int pad[4];
    set(void*);
    ~set();
};
}
class GuiCommands {
public:
    int pad[10];
    GuiCommands(); ~GuiCommands();
};
namespace ECBase { class ECString; }
unsigned __cdecl Crc32Wide(void*,int);
namespace SmartData {
class IAttribute {
public:
    virtual void* FindMember(unsigned);
    virtual ~IAttribute();
    virtual int HasMember(unsigned);
    virtual void AddMember(unsigned,void*);
    virtual void RemoveMember(unsigned);
    virtual unsigned char SetMemberName(const std::wstring&,unsigned);
};
class SmartObject {
public:
    int pad0[7];
    IAttribute members;
    int pad20[14];
    SmartObject(); ~SmartObject();
};
class NoMemberLookup {}; class InternalStorage {}; class ObserverNotification {};
template<class T,class L,class S,class N> class Attribute {
public:
    int pad[4];
    Attribute(const T&) throw(); ~Attribute();
};
template<class L,class S,class N> class Attribute<ECBase::ECString,L,S,N> {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08();
    virtual void vf0C(); virtual void vf10(); virtual void vf14();
    virtual void vf18(); virtual void vf1C(); virtual void vf20();
    virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38();
    virtual void vf3C(); virtual void vf40(); virtual void vf44();
    virtual void vf48(); virtual void vf4C(); virtual void vf50();
    virtual void Set(const std::wstring&);
    int pad[9];
    Attribute(const std::wstring&); ~Attribute();
};
class TokenManager {
public:
    int unk0;
    IAttribute tokens;
    static TokenManager* Get();
    void SetObject(unsigned,SmartObject*);
};
}
namespace Graphics { class MaterialState; }
namespace Multithreading { template<class T> class SynchSafePointer; }
namespace GUI {
class ScaleformManager : public Messages::MessageReceiver {
public:
    GFxLoader loader;
    bool running, running_15, unk16;
    GuiMovieDefCache movieDefs;
    GuiMovieViewCache movieViews;
    std::set<void*> movies;
    std::vector<unsigned int> hoveredMovies, draggedMovies;
    GuiMovie* pressedMovie;
    int unkA4;
    GuiCommands commands;
    ScaleformAtlas atlas;
    SmartData::SmartObject smartObject;
    SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> enableDebugMovie;
    SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> platform;
    std::wstring keyboardFilter;
    std::vector<Multithreading::SynchSafePointer<Graphics::MaterialState> > sharedAtlasTextures, iconAtlasTextures;
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual int RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~ScaleformManager();
    __forceinline void RegisterObject(const wchar_t* key) { std::wstring name(key); SmartData::TokenManager* manager=SmartData::TokenManager::Get(); unsigned hash=Crc32Wide((void*)name.c_str(),name.size); manager->SetObject(hash,&smartObject); manager->tokens.SetMemberName(name,hash); }
    __forceinline void RegisterDebug(const wchar_t* key) { std::wstring name(key); SmartData::IAttribute* members=&smartObject.members; unsigned hash=Crc32Wide((void*)name.c_str(),name.size); members->AddMember(hash,&enableDebugMovie); members->SetMemberName(name,hash); }
    __forceinline void RegisterPlatform(const wchar_t* key) { std::wstring name(key); unsigned hash=Crc32Wide((void*)name.c_str(),name.size); smartObject.members.AddMember(hash,&platform); smartObject.members.SetMemberName(name,hash); }
    __forceinline void SetPlatform(const wchar_t* s) { std::wstring text(s); platform.Set(text); }
    ScaleformManager();
};
}
extern GUI::ScaleformManager* g_scaleformManager;
// FUNCTION: 0x00517790
GUI::ScaleformManager::ScaleformManager()
 : loader(new GFxFileOpener,new GFxZlibSupport,new GFxJpegSupport),
 running(false), running_15(true), unk16(false), movieDefs(SmartPtr<GFxResource>(0)), movieViews(ViewPtr(0)),
 movies(0), hoveredMovies(0), draggedMovies(0), pressedMovie(0), enableDebugMovie(true), platform(std::wstring()), sharedAtlasTextures(0), iconAtlasTextures(0)
{
    g_scaleformManager = this;
    RegisterObject(L"Scaleform");
    RegisterDebug(L"EnableDebugMovie");
    RegisterPlatform(L"Platform");
    SetPlatform(L"PC");
}

#include "gfx/GRefCount.h"
#include "GFxState.h"
#include "GFxResource.h"
#include "GFxMovieView.h"
#undef GetClassInfo
#undef RegisterClass
#include <stddef.h>
extern int DAT_00C3FAE8;

class GFxJpegSupport : public GFxState { public:
    void* operator new(size_t n) {
        void* p = GMemory::Alloc(n);
        if (p) {
            GRefCountBaseImpl::InitNewRefCountMem((GRefCountBaseImpl*)p);
        }
        return p;
    }
    void operator delete(void*);
 GFxJpegSupport(); };
class __declspec(novtable) GFxZlibSupportBase : public GFxState { public: GFxZlibSupportBase() : GFxState(0x1d) {} };
class GFxZlibSupport : public GFxZlibSupportBase { public:
    void* operator new(size_t n) {
        void* p = GMemory::Alloc(n);
        if (p) {
            GRefCountBaseImpl::InitNewRefCountMem((GRefCountBaseImpl*)p);
        }
        return p;
    }
    void operator delete(void*);
 virtual void* vfunction2(int); virtual void FUN_0090CDE0(struct GFxStream*, unsigned char*, unsigned); GFxZlibSupport() {} virtual ~GFxZlibSupport() {} };
class __declspec(novtable) GFxFileOpenerBase : public GFxState { public: GFxFileOpenerBase():GFxState(10) { DAT_00C3FAE8=0; } };
class GFxFileOpener : public GFxFileOpenerBase { public:
    void* operator new(size_t n) {
        void* p = GMemory::Alloc(n);
        if (p) {
            GRefCountBaseImpl::InitNewRefCountMem((GRefCountBaseImpl*)p);
        }
        return p;
    }
    void operator delete(void*);
 virtual void* vfunction2(const char*); virtual __int64 vfunction3(const char*); virtual struct GFxFile* OpenFileChecked(const char*, struct GFxLog*); GFxFileOpener() {} virtual ~GFxFileOpener() {} };

namespace Messages { class MessageReceiver { public: MessageReceiver(); virtual void* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual void RegisterMessageHandlers(); virtual ~MessageReceiver(); int x; }; }
namespace std { class wstring { public: wstring(); ~wstring(); int pad[7]; }; template<class T> class vector { public: vector(unsigned); ~vector(); int pad[4]; }; template<class T> class set { public: set(void*); ~set(); int pad[4]; }; }
class GFxLoader { public: GFxLoader(const GPtr<GFxFileOpener>&,const GPtr<GFxZlibSupport>&,const GPtr<GFxJpegSupport>&); ~GFxLoader(); int pad[4]; };
class GFxResource;
class GuiMovieDefCache { public: GuiMovieDefCache(GPtr<GFxResource>); ~GuiMovieDefCache(); int pad[11]; };
class GuiMovieViewCache { public: GuiMovieViewCache(GPtr<GFxMovieView>); ~GuiMovieViewCache(); int pad[11]; };
class GuiCommands { public: GuiCommands(); ~GuiCommands(); int pad[10]; };
namespace GUI { class ScaleformAtlas { public: ScaleformAtlas(); ~ScaleformAtlas(); int pad[26]; }; }
namespace ECBase { class ECString; }
namespace SmartData { class SmartObject { public: SmartObject(); ~SmartObject(); int pad[22]; }; class NoMemberLookup {}; class InternalStorage {}; class ObserverNotification {}; template<class T,class L,class S,class N> class Attribute { public: Attribute(const T&); ~Attribute(); int pad[4]; }; template<> class Attribute<bool,NoMemberLookup,InternalStorage,ObserverNotification> { public: Attribute(const bool&) throw(); ~Attribute(); int pad[4]; }; template<> class Attribute<ECBase::ECString,NoMemberLookup,InternalStorage,ObserverNotification> { public: Attribute(const std::wstring&); ~Attribute(); int pad[4]; }; }
namespace Graphics { class MaterialState; }
namespace Multithreading { template<class T> class SynchSafePointer {}; }
namespace GUI { class ScaleformManager : public Messages::MessageReceiver { public:
 GFxLoader loader; GuiMovieDefCache defs; GuiMovieViewCache views; std::set<void*> movies; std::vector<unsigned int> hovered,dragged; int padA0[2]; GuiCommands commands; ScaleformAtlas atlas; SmartData::SmartObject object; SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> debug; SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> platform; int pad1B0[6]; std::wstring keyboard; std::vector<Multithreading::SynchSafePointer<Graphics::MaterialState> > shared,icon;
 ScaleformManager(const ScaleformManager&); virtual void* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual void RegisterMessageHandlers(); virtual ~ScaleformManager(); }; }
// FUNCTION: 0x00517C50
GUI::ScaleformManager::ScaleformManager(const ScaleformManager& other) : loader(*new GFxFileOpener,*new GFxZlibSupport,*new GFxJpegSupport), defs(GPtr<GFxResource>()), views(GPtr<GFxMovieView>()), movies(0), hovered(0), dragged(0), debug(false), platform(std::wstring()), shared(0), icon(0) {}


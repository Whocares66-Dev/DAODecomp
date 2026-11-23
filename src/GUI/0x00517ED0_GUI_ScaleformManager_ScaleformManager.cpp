#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
namespace ECBase { class ECString; }
namespace std {
template<class K, class V> struct map;

// The cache header supplies the tree layout. These maps also use _Erase
// to clear the nodes while keeping their sentinel.
template<class V> struct map<ECBase::ECString, V> : map<const ECBase::ECString, V> {
    void _Erase(void*);
    __forceinline void clear() {
        _Erase(this->head->parent);
        this->head->parent = this->head;
        this->size = 0;
        this->head->left = this->head;
        this->head->right = this->head;
    }
};
}
#define wstring ViewCacheWString
#include "GuiMovieViewCache.h"  // verified class header (tools/adopt.py)
#undef wstring
#undef GetClassInfo
#undef RegisterClass
#define throw(...)
#include "GFxLoader.h"  // verified class header (tools/adopt.py)
#undef throw
#define wstring CommandWString
#define map CommandMap
#define _Tree CommandTree
#include "GuiCommands.h"  // verified class header (tools/adopt.py)
#undef _Tree
#undef map
#undef wstring
#include "GUI/ScaleformAtlas.h"  // verified class header (tools/adopt.py)
namespace ECBase { class ECString; }
using ECBase::ECString;
class GFxMovieView;
class GFxMovieDef;
class GuiMovie;
template<class T> class GPtr;

namespace General { class SafePointer; }
namespace Multithreading { class SynchSafePointer; }

class GuiMovieDefCache {
public:
    std::map<ECString, GFxMovieDef*> views;
    int pad[8];
    ~GuiMovieDefCache();
};

namespace std {
template<> class list<GuiMovie*> {
public:
    int pad[4];
    ~list();
};
template<> class vector<General::SafePointer> {
public:
    int pad[4];
    void Clear(bool);
    void _Tidy();
    ~vector() { _Tidy(); }
};
template<> class vector<void*> {
public:
    int pad[4];
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace SmartData {
class SmartObject { public: ~SmartObject(); int pad[0x58 / 4]; };
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};
template<class T, class A, class B, class C> class Attribute {
public:
    ~Attribute();
    int pad;
};
}

namespace GUI {
class ScaleformManager : public Messages::MessageReceiver {
public:
    GFxLoader loader;
    bool running;
    GuiMovieDefCache movieDefs;
    GuiMovieViewCache movieViews;
    std::list<GuiMovie*> movies;
    std::vector<void*> hoveredMovies;
    std::vector<void*> draggedMovies;
    GuiMovie* pressedMovie;
    int padA0;
    GuiCommands commands;
    ScaleformAtlas atlas;
    SmartData::SmartObject smartObject;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> enableDebugMovie;
    int padB0[3];
    SmartData::Attribute<ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> platform;
    int padC0[9];
    std::wstring keyboardFilter;
    std::vector<General::SafePointer> sharedAtlasTextures;
    std::vector<Multithreading::SynchSafePointer> iconAtlasTextures;

    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual int RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~ScaleformManager();
    void StopAllMovies();
};
}

// FUNCTION: 0x00517ED0
GUI::ScaleformManager::~ScaleformManager() {
    running = true;
    StopAllMovies();
    movieViews.views.clear();
    movieDefs.views.clear();
    sharedAtlasTextures.Clear(false);
}

// best attempt, score 4 (0 = match), Claude Haiku 5.5: Score 4: 0 bytes differ, whole function matches byte for byte. Only reference problem: the checker wants the GFxLoader destructor declared as ??1GFxLoader@@UAE@XZ at 0x0090c400. NAME: 0x0090c400 library name "??1GFxLoader@@UAE@XZ" cannot be right as a C++ name: it is the mangled form of ~GFxLoader (GFxLoader::~GFxLoader, virtual, global class); I declared it as virtual ~GFxLoader(). Library keeper should rename it to GFxLoader::~GFxLoader. Shapes that worked: map clear() as inline member of std::map stand-in (reads head via this/edi), std::map layout comp/head/size, member stand-ins padded to exact offsets, vector<void*> with throw() _Tidy.
// Candidate for 0x00517ED0 GUI::ScaleformManager::~ScaleformManager. Check: python tools/daocheck.py <this file>

class ECString;
class GFxMovieView;
class GFxMovieDef;
class GuiMovie;
template<class T> class GPtr;

namespace std {
struct MapNode { MapNode* left; MapNode* parent; MapNode* right; };
template<class K, class V> class map {
public:
    int comp;
    MapNode* head;
    unsigned size;
    void _Erase(void* node);
    void clear() {
        _Erase(head->parent);
        head->parent = head;
        size = 0;
        head->left = head;
        head->right = head;
    }
};
template<class T> class list {
public:
    ~list();
    int pad[4];
};
template<class T> class vector {
public:
    void Clear(bool keep);
    void _Tidy();
    ~vector() { _Tidy(); }
    int pad[4];
};
template<> class vector<void*> {
public:
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    int pad[4];
};
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
    int pad[7];
};
}

namespace General { class SafePointer; }
namespace Multithreading { class SynchSafePointer; }

class GFxLoader {
public:
    virtual ~GFxLoader();
    int pad[2];
};

class GuiMovieDefCache {
public:
    std::map<ECString, GFxMovieDef*> views;
    int pad[8];
    ~GuiMovieDefCache();
};

class GuiMovieViewCache {
public:
    std::map<ECString, GPtr<GFxMovieView>> views;
    int pad[8];
    ~GuiMovieViewCache();
};

class GuiCommands { public: ~GuiCommands(); int pad[10]; };
namespace GUI { class ScaleformAtlas { public: ~ScaleformAtlas(); int pad[0x68 / 4]; }; }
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

namespace Messages {
class MessageReceiver {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver();
    int baseData;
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

    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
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

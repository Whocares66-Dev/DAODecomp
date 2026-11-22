// Candidate for 0x006910D0 GameModeDialog::Leave. Check: python tools/daocheck.py <this file>

#include <xmmintrin.h>
// Verified InputModes declarations, with missing wstring constructor overloads added.
// Kept here because the shared header cannot declare the constructors this function calls.
#include <windows.h>
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
class wstring { public: wstring(); wstring(const char*); wstring(const wchar_t*); ~wstring(); int compare(unsigned, unsigned, const wchar_t*, unsigned) const; int pad0[5]; unsigned len, cap; };
template<class K, class V> class map { public:
 void* _Lbound(const void* key); void* find(void* out, void* key); unsigned erase(void* key); bool insert(const void* name, const V& group); V* operator[](K* key);
 int unk0; void* head;
};
template<class K, class V> class pair { public: pair(const void*, const V&); ~pair(); int pad0[0xa4 / 4]; };
}
class InputModeGroup { public:
 InputModeGroup(); InputModeGroup(const InputModeGroup&); InputModeGroup& operator=(const InputModeGroup&); ~InputModeGroup();
 bool AllowsInput(const std::wstring&); bool BarsInput(const std::wstring&); bool AllowsText(const std::wstring&); bool BarsText(const std::wstring&);
 int pad0[0x22];
};
namespace std {

template<class T> class _Tree {
public:
    struct _Node {
        _Node* left;
        _Node* parent;
        _Node* right;
        std::wstring key;
        T second;
    };
    class const_iterator {
    public:
        const_iterator() : _Mycont(0), _Ptr(0) {}
        const_iterator(_Tree* c, _Node* p) : _Mycont(c), _Ptr(p) {}
        __declspec(noalias) void _Inc();
        __forceinline _Node* operator->() const {
            _Tree* cont = _Mycont;
            _Node* ptr = _Ptr;
            if (cont == 0) _invalid_parameter_noinfo();
            if (ptr == cont->_Myhead) _invalid_parameter_noinfo();
            return ptr;
        }
        __forceinline bool operator==(const const_iterator& r) const {
            _Tree* cont = _Mycont;
            _Node* end = r._Ptr;
            if (cont == 0 || cont != r._Mycont) _invalid_parameter_noinfo();
            return _Ptr == end;
        }
        _Tree* _Mycont;
        _Node* _Ptr;
    };
    const_iterator begin() { return const_iterator(this, _Myhead->left); }
    const_iterator end() { return const_iterator(this, _Myhead); }
    unsigned size() const { return _Mysize; }
    int pad0;
    _Node* _Myhead;
    unsigned _Mysize;
};
}
class NamedWStringMap {
public:
    NamedWStringMap(void*);
    struct Iterator {
        std::_Tree<InputModeGroup*>::const_iterator it;
        bool valid;
    };
    void Begin(Iterator& i) {
        if (map.size() != 0) {
            i.it = map.begin();
            i.valid = true;
        } else { i.valid = false; }
    }
    InputModeGroup* const& Value(const Iterator& i) const {
        return i.valid ? i.it->second : defaultValue;
    }
    void Next(Iterator& i) {
        if (i.valid) {
            i.it._Inc();
            if (i.it == map.end()) i.valid = false;
        }
    }
    std::_Tree<InputModeGroup*> map;
    std::wstring defaultName;
    InputModeGroup* defaultValue;
};

class InputModes { public:
 class GroupByName { public: GroupByName(InputModeGroup); ~GroupByName(); std::map<std::wstring, InputModeGroup> map; int pad8[(0xb0-8)/4]; };
 InputModes(); static void* Get();
 int* FindName(int*, void*); bool AllowsInput(const std::wstring&); bool AllowsText(const std::wstring&); void Pop(void*); void* GroupAt(void*); void DefineGroup(void*); void Group(void*); void Activate(int*, std::wstring*); void Push(std::wstring*); void Deactivate(int*, void*);
 int* FUN_00890300(int*, InputModes*, int*, const std::pair<const std::wstring, InputModeGroup>&);
 GroupByName groupByName; InputModeGroup* slots[3]; NamedWStringMap map;
};

#include "Eclipse/IGraphics.h"
namespace Renderer {
class FrameBufferEffect;
}

namespace General {
class SafePointer {
public:
    void* ptr;
    void* Assign(void* target);
};
}

class CutscenePlayer {
public:
    ~CutscenePlayer();
};

class Conversation {
public:
    ~Conversation();
};

namespace Math { struct Vector4f; }
struct Quaternion;

class CameraRig {
public:
    void ClearBehaviours();
    void SetPosition(const Math::Vector4f* pos, float seconds, int ease);
    void SetOrientation(Quaternion* ori, float seconds, bool ease);
    void SetFOV(float fov, float seconds, int ease);
};

class GameModeController {
public:
    void ShowRoofsForScene(bool restore);
};

class CCParty {
public:
    void CatchUpMembers();
};

class SoundManager {
public:
    static SoundManager* Get();
    unsigned char UnloadProject(void* name, unsigned char force);
};

class IGUISystem {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void NoOp_8C();
    virtual void v36(); virtual void NoOp_94();
};

class MovementPath { public: int unk0; int inTheWayTimerMs; };
class CCCreature { public: MovementPath* Movement(); };
class CCObject { public: virtual void vf0(); virtual void vf4(); virtual void vf8(); virtual void vfC(); virtual CCCreature* AsCreature(); };

class CClientExoApp {
public:
    char pad0[0x114];
    GameModeController* gameModeController;
    char pad1[0x158 - 0x118];
    IGUISystem* guiSystem;
    CCParty* GetParty();
    CCObject* GetObjectById(unsigned id);
    void SetPaused(int paused, unsigned char force);
};

class Core {
public:
    template<class T> void VectorRemoveValue(const T& value);
};

namespace ECBase { class ECString; }
namespace SmartData {
class NoMemberLookup; class InternalStorage; class ObserverNotification;
template<class T, class L, class S, class N> class Attribute {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20();
    virtual void vf54(const std::wstring& value);
};
}

namespace Math {
__declspec(align(16)) struct Vector4f {
    union { __m128 vec; struct { float x, y, z, w; }; };
    Vector4f() {}
    __forceinline Vector4f(float a, float b, float c) : x(a), y(b), z(c) {}
};
}
using Math::Vector4f;
struct Quaternion { float x, y, z, w; };
__forceinline void AssignVector(Vector4f& out, const Vector4f& in) { out.vec = in.vec; }

class GameMode {
public:
    char pad0[0x58];
    CameraRig* cameraRig;
    char pad1[0x84 - 0x5c];
    void Leave(int arg);
};

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std {
template<class T> class vector {
public:
    int pad0;
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
    unsigned int size() const { return _Myfirst == 0 ? 0 : (unsigned int)(_Mylast - _Myfirst); }
    T& operator[](unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(_Myfirst + n);
    }
};
}

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    void Clear(bool freeMemory);
    static T s_default;
    T& operator[](unsigned int i) {
        if (i < this->size()) return std::vector<T>::operator[](i);
        return s_default;
    }
};
}

class GameModeDialog : public GameMode {
public:
    char pad1[0x104 - 0x84];
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> picture;
    char pad2[0x180 - 0x108];
    Vector4f savedCameraPosition;
    Quaternion savedCameraOrientation;
    float savedCameraFov;
    char pad3[0x1c8 - 0x1a4];
    Conversation* conversation;
    char pad4[0x1ec - 0x1cc];
    std::wstring soundProjectName;
    CutscenePlayer* lineCutscene;
    char pad5[0x235 - 0x20c];
    bool wasPaused;
    char pad6[0x254 - 0x236];
    int queuedReply;
    char pad7[0x2bd - 0x258];
    bool guiShown;
    bool began;
    char pad8[0x2cc - 0x2bf];
    Renderer::FrameBufferEffect* depthOfFieldEffect;
    Vector4f boundsMin;
    Vector4f boundsMax;
    ECBase::ECDynArray<unsigned int> keptCreatures;
    General::SafePointer safe300;
    char pad10[0x308 - 0x304];
    bool leaving;

    void ReactivateHostiles();
    void Leave(int arg);
};

extern Eclipse::IGraphics* g_graphics;
extern CClientExoApp* g_clientExoApp;
extern Core g_screenFrameBufferEffects;
void operator_delete(void* p);

// FUNCTION: 0x006910D0
void GameModeDialog::Leave(int arg)
{
    void* slot;
    leaving = true;
    g_graphics->EndPillarbox();
    CutscenePlayer* p = lineCutscene;
    if (p != 0) {
        delete p;
        lineCutscene = 0;
    }
    queuedReply = -1;
    if (depthOfFieldEffect != 0) {
        slot = depthOfFieldEffect;
        g_screenFrameBufferEffects.VectorRemoveValue(slot);
    }
    {
        std::wstring tmp("");
        picture.vf54(tmp);
    }
    if (g_clientExoApp != 0 && g_clientExoApp->GetParty() != 0) {
        g_clientExoApp->GetParty()->CatchUpMembers();
    }
    g_clientExoApp->guiSystem->NoOp_94();
    g_clientExoApp->guiSystem->NoOp_8C();
    guiShown = false;
    if (began) {
        began = false;
        ReactivateHostiles();
        {
            std::wstring name(L"GameModeDialog");
            slot = 0;
            ((InputModes*)InputModes::Get())->Deactivate((int*)&slot, &name);
        }
        cameraRig->ClearBehaviours();
        cameraRig->SetPosition(&savedCameraPosition, 0.0f, 0);
        cameraRig->SetOrientation(&savedCameraOrientation, 0.0f, 0);
        cameraRig->SetFOV(savedCameraFov, 0.0f, 0);
        g_clientExoApp->gameModeController->ShowRoofsForScene(true);
    }
    if (conversation != 0) {
        SoundManager::Get()->UnloadProject(&soundProjectName, 0);
        Conversation* c = conversation;
        if (c != 0) {
            delete c;
            conversation = 0;
        }
    }
    {
        Vector4f zero(0.0f, 0.0f, 0.0f);
        AssignVector(boundsMin, zero);
        zero.x = 0.0f; zero.y = 0.0f; zero.z = 0.0f;
        AssignVector(boundsMax, zero);
    }
    for (unsigned int i = 0; i < keptCreatures.size(); ++i) {
        CCObject* obj = g_clientExoApp->GetObjectById(keptCreatures[i]);
        if (obj) {
            CCCreature* creature = obj->AsCreature();
            if (creature) {
                MovementPath* movement = creature->Movement();
                if (movement) movement->inTheWayTimerMs = 0;
            }
        }
    }
    if (arg == -1) {
        safe300.Assign(0);
    }
    if (wasPaused) {
        g_clientExoApp->SetPaused(1, 0);
    }
    GameMode::Leave(arg);
    leaving = false;
}

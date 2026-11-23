namespace ECBase { template<class T> class ECDynArray; }
// TokenPath uses the game's out-of-line wide string operations.
#define wstring VC8WString
#include "SmartData/IAttribute.h"
#undef wstring
#include "SmartData/TokenPath.h"

// Observer's header supplies a separate container stand-in for its private member.
#include "Messages/Observer.h"

namespace SmartData {
class NullAttribute;
extern NullAttribute g_nullAttribute;
}

namespace std {
template<> vector<SmartData::IAttribute*>::vector(unsigned);
template<> void vector<SmartData::IAttribute*>::_Tidy() throw();
template<> vector<SmartData::TokenPath>::vector(unsigned);
template<> vector<SmartData::TokenPath>::~vector();
}

namespace ECBase {
template<> class ECDynArray<SmartData::IAttribute*> : public std::vector<SmartData::IAttribute*> {
    typedef SmartData::IAttribute* Element;
public:
    explicit ECDynArray(unsigned count) : std::vector<Element>(count) {}

    __forceinline Element& operator[](unsigned index) {
        if (index < size())
            return std::vector<Element>::operator[](index);
        return s_default;
    }

    static Element s_default;
};

template<> class ECDynArray<SmartData::TokenPath> : public std::vector<SmartData::TokenPath> {
    typedef SmartData::TokenPath Element;
public:
    explicit ECDynArray(unsigned count) : std::vector<Element>(count) {}

    __forceinline Element& operator[](unsigned index) {
        if (index < size())
            return std::vector<Element>::operator[](index);
        return s_default;
    }

    static Element s_default;
};
}

namespace SmartData {
class TokenManager {
public:
    static TokenManager* Get();
    IAttribute* ResolvePath(const TokenPath& path, std::vector<IAttribute*>* trail);
    std::wstring ReplaceTokens(const std::wstring& text, std::vector<TokenPath>* paths);
};

class TokenStringObserver : public Messages::Observer {
public:
    virtual void UpdateValue();
    virtual void OnNotify(void* attribute);
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~TokenStringObserver();

    void Resolve(Messages::Observable* skipOwner);
    static bool s_updateEnabled;
    std::wstring text;
    bool resolved;
    bool dirty;
    bool singlePath;
    IAttribute* finalAttribute;
    int unk38;
    float delay;
    float elapsed;
};

__forceinline Messages::Observable* GetObservable(IAttribute* attribute) {
    // The verified IAttribute header still declares slot 0x48 with a void return.
    typedef Messages::Observable* (__thiscall *Accessor)(IAttribute*);
    return (*reinterpret_cast<Accessor**>(attribute))[0x48 / sizeof(Accessor)](attribute);
}
}

// FUNCTION: 0x005C7AC0
void SmartData::TokenStringObserver::Resolve(Messages::Observable* skipOwner) {
    if (s_updateEnabled) {
        StopObservingAll();
        ECBase::ECDynArray<IAttribute*> trail(0);
        if (singlePath) {
            finalAttribute = TokenManager::Get()->ResolvePath(TokenPath(text, '.'), &trail);
        } else {
            ECBase::ECDynArray<TokenPath> paths(0);
            TokenManager::Get()->ReplaceTokens(text, &paths);
            for (unsigned i = 0; i < paths.size(); ++i)
                TokenManager::Get()->ResolvePath(paths[i], &trail);
        }

        bool failed = false;
        for (unsigned i = 0; i < trail.size(); ++i) {
            if (!trail[i] || trail[i] == reinterpret_cast<IAttribute*>(&g_nullAttribute)) {
                failed = true;
                break;
            }
            Messages::Observable* owner = GetObservable(trail[i]);
            if (owner && owner != skipOwner)
                Observe(owner);
        }
        resolved = !failed;
        UpdateValue();
    }
}
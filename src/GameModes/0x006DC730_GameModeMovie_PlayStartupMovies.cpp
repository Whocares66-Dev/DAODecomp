namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    int pad0[5];
    unsigned size;
    int pad1;
};
}

namespace ECBase { class ECString : public std::wstring {}; }

class EclipseGame {
public:
    static EclipseGame* Get();
    char pad0[0x209];
    char f209;
    char pad1[0x259 - 0x20A];
    char f259;
};

class Stub {
public:
    bool GetByte_0xC();
};

namespace std {
template<class T> struct vector {
    int unk0;
    T* m_first;
    T* m_last;
    T* m_end;
    __forceinline unsigned size() const { return m_first == 0 ? 0 : m_last - m_first; }
};
}
namespace SmartData {
struct NoMemberLookup; struct InternalStorage; struct ObserverNotification;
template<class T, class L, class S, class N> struct Attribute { int data[10]; };
}
namespace ECBase { template<class T> class ECDynArray : public std::vector<T> {}; }

class CClientOptions {
public:
    ECBase::ECString& GetStartupMovie(unsigned int index);
    char pad0[0x888];
    int unk888;
    int unk88C;
};

extern CClientOptions* g_ClientOptions;

class GameModeMovie {
public:
    void QueueMovie(std::wstring* name);
    void PlayMovie(std::wstring* name);
    unsigned char PlayStartupMovies();
    char pad0[0x88];
    std::vector<std::wstring> movieQueue;
    bool returnToStartMenu;
    bool disabled;
};

// FUNCTION: 0x006DC730
unsigned char GameModeMovie::PlayStartupMovies()
{
    GameModeMovie* self = this;
    CClientOptions* opts = g_ClientOptions;
    bool skip = ((Stub*)((char*)opts + 0x530))->GetByte_0xC() || EclipseGame::Get()->f209 != 0;
    if (!self->disabled && !skip && EclipseGame::Get()->f259 == 0) {
        unsigned count;
        if (opts->unk888 == 0)
            count = 0;
        else
            count = (opts->unk88C - opts->unk888) / 40;
        for (unsigned index = 0; index < count; index++) {
            std::wstring* name = &opts->GetStartupMovie(index);
            if (name->size > 0)
                QueueMovie(name);
        }
        if (movieQueue.size() != 0) {
            returnToStartMenu = true;
            PlayMovie(&std::wstring());
            return 1;
        }
    }
    return 0;
}

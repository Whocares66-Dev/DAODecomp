// Candidate for 0x006DC660 GameModeMovie::QueueMovie. Check: python tools/daocheck.py <this file>

namespace std {
    template<class T> struct vector {
        void push_back(T* value);
    };
    struct wstring {
        int pad0[5];
        unsigned unk14;
    };
}

class GameModeMovie {
public:
    char pad0[0x88];
    std::vector<std::wstring> movieQueue;
    void QueueMovie(std::wstring* name);
};

// FUNCTION: 0x006DC660
void GameModeMovie::QueueMovie(std::wstring* name)
{
    if (name->unk14 > 0u) {
        movieQueue.push_back(name);
    }
}

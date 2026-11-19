namespace std {
template<class T> struct vector {
    ~vector();
    int pad0[5];
};
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
    int pad0[7];
};
}

class GameMode {
public:
    GameMode(const GameMode& other);
    virtual ~GameMode();
    virtual void* GetClassInfo();
    virtual void* Clone();
    char pad0[0x84 - 0x04];
};

class GameModeMovie : public GameMode {
public:
    GameModeMovie(const GameModeMovie& other);
    virtual ~GameModeMovie();
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    int pad0[(0x88 - 0x84) / 4];
    std::vector<std::wstring> movieQueue;
};

// FUNCTION: 0x006DC530
void* GameModeMovie::Clone()
{
    return new GameModeMovie(*this);
}

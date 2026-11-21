struct Movie;

struct GFxEvent {
    unsigned type;
    bool unk4;

    __forceinline GFxEvent(unsigned eventType)
    {
        unk4 = false;
        type = eventType;
    }
};

struct Event : GFxEvent {
    unsigned cursorType;
    unsigned mouseIndex;

    __forceinline Event(unsigned index, unsigned cursor)
        : GFxEvent(12), cursorType(cursor), mouseIndex(index) {}
};

struct Callback {
    virtual void slot0();
    virtual void Handle(Movie* movie, const GFxEvent& event);
};

struct Movie {
    char pad0[0xcc];
    Callback* handler;
};

// Sends the requested cursor type and mouse index to the movie's user event handler.
// FUNCTION: 0x009BF6E0
bool FUN_009BF6E0(Movie* __restrict movie, unsigned mouseIndex, unsigned cursorType)
{
    if (movie->handler) {
        Event event(mouseIndex, cursorType);
        movie->handler->Handle(movie, event);
        return true;
    }
    return false;
}

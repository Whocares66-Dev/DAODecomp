typedef void (__fastcall *MovieFn)(void*, int);

struct MovieCallback {
    int unk0;
    MovieFn fn;
};

class GuiMovie {
public:
    int* GetMovieView(void** ref);
    char pad0[8];
    MovieCallback* cb;
};

namespace GUI {
class MovieViewEquals {
public:
    int unk0;
    bool operator()(void* movie);
};
}

// FUNCTION: 0x00511070
bool GUI::MovieViewEquals::operator()(void* movie)
{
    int* view = ((GuiMovie*)movie)->GetMovieView(&movie);
    bool eq = (*view == unk0);
    if (movie) {
        ((GuiMovie*)movie)->cb->fn(movie, 0);
    }
    return eq;
}

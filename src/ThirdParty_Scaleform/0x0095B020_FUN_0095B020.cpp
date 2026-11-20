class GFxMovieRoot {
public:
    int pad0[0x8f4 / 4];
    int unk8F4;
    void vfunction33(int value);
};

// FUNCTION: 0x0095B020
void GFxMovieRoot::vfunction33(int value) {
    unk8F4 = value;
}

class GFxMovieRoot {
public:
    int pad0[0x9bc / 4];
    int field_9BC;
    void vfunction45(int value);
};

// FUNCTION: 0x0095B060
void GFxMovieRoot::vfunction45(int value) {
    field_9BC = value;
}

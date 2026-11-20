class GFxMovieRoot {
public:
    int pad0[57];
    unsigned char field_E4;
    void vfunction51(unsigned char value);
};

// FUNCTION: 0x0095B000
void GFxMovieRoot::vfunction51(unsigned char value) {
    field_E4 = value;
}

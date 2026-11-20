class GFxMovieRoot {
public:
    char pad0[0xE8];
    unsigned char field_E8;
    void vfunction52(unsigned char value);
};

// FUNCTION: 0x0095B010
void GFxMovieRoot::vfunction52(unsigned char value) {
    field_E8 = value;
}

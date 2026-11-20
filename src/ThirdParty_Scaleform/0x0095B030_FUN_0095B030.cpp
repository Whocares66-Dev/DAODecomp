class GFxMovieRoot {
public:
    float vfunction35();
    int pad0[0x8F4 / 4];
    unsigned char unk8F4[3];
    unsigned char unk8F7;
};

// FUNCTION: 0x0095B030
float GFxMovieRoot::vfunction35() {
    return (float)unk8F7 / 255.0;
}

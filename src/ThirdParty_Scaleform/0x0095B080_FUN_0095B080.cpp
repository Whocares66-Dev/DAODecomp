// Candidate for 0x0095B080 FUN_0095B080. Check: python tools/daocheck.py <this file>

class GFxMovieRoot {
public:
    char pad0[0x9cb];
    unsigned char flag9CB;
    void FUN_0095B080(unsigned char v);
};

// FUNCTION: 0x0095B080
void GFxMovieRoot::FUN_0095B080(unsigned char v) {
    flag9CB = v;
}

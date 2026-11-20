// Stand-in for the movie root: only the byte at +0x9CA matters here.
class GFxMovieRoot {
public:
    int pad0[626];      // +0x000 .. +0x9C7 (2504 bytes)
    short pad1;         // +0x9C8
    bool unk9CA;        // +0x9CA

    // Returns the flag at +0x9CA and clears it when clear is true.
    bool ReadAndClearFlag(bool clear);
};

// FUNCTION: 0x0094D930
bool GFxMovieRoot::ReadAndClearFlag(bool clear)
{
    bool r = unk9CA;
    if (clear)
        unk9CA = false;
    return r;
}

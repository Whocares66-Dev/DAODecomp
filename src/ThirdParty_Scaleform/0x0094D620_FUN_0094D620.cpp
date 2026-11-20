struct GFxMovieRoot {
    int pad[14];
    struct Block { int words[13]; } data;

    void vfunction22(void* destination);
};

// FUNCTION: 0x0094D620 GFxMovieRoot::vfunction22
void GFxMovieRoot::vfunction22(void* destination)
{
    *static_cast<Block*>(destination) = data;
}

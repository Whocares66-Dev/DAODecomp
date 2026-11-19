class CBWCBlowFish {
public:
    static void __stdcall LoadBlock(unsigned char* src, void* block);
};

// FUNCTION: 0x004F1E60
void __stdcall CBWCBlowFish::LoadBlock(unsigned char* src, void* block)
{
    char cVar2;
    unsigned int* w = (unsigned int*)block;
    *w = 0;
    cVar2 = 4;
    do {
        cVar2 = cVar2 + -1;
        *w = *src++ | (*w << 8);
    } while (cVar2 != 0);
    w[1] = 0;
    cVar2 = 4;
    do {
        cVar2 = cVar2 + -1;
        w[1] = *src++ | (w[1] << 8);
    } while (cVar2 != 0);
}

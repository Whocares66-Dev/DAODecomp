class GFxImageResource {
public:
    int pad0[3];
    void* unkC;
    unsigned int GetHeight();
};

// FUNCTION: 0x00518780
unsigned int GFxImageResource::GetHeight()
{
    void* image = unkC;
    if (image)
        return ((unsigned int (__thiscall *)(void*))(*(void***)image)[2])(image);
    return 0;
}

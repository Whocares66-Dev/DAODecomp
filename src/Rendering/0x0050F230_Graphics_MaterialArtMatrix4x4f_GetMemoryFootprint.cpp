namespace Graphics {

struct MaterialArtMatrix4x4f {
    char pad0[0x60];
    void GetMemoryFootprint(unsigned int* own, unsigned int* children);
};

}

// FUNCTION: 0x0050F230
void Graphics::MaterialArtMatrix4x4f::GetMemoryFootprint(unsigned int* own, unsigned int* children)
{
    *own = 0;
    *children = 0;
    *own += 0x60;
}

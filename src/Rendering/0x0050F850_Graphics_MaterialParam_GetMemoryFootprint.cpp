namespace Graphics {

class MaterialParam {
public:
    void GetMemoryFootprint(unsigned int* own, unsigned int* children);
};

}

// FUNCTION: 0x0050F850
void Graphics::MaterialParam::GetMemoryFootprint(unsigned int* own, unsigned int* children)
{
    *own = 0;
    *children = 0;
    *own = *own + 0x24;
}

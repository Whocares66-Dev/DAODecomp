// Candidate for 0x004F6B00 Graphics::MaterialSemantic::RemoveCategories. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Graphics {
class MaterialSemantic {
public:
    void RemoveCategories(unsigned int low, unsigned int high);
    int pad0[12];
    unsigned int categoriesLo;
    unsigned int categoriesHi;
};
}

// FUNCTION: 0x004F6B00
void Graphics::MaterialSemantic::RemoveCategories(unsigned int low, unsigned int high)
{
    categoriesLo &= ~low;
    categoriesHi &= ~high;
}

// Candidate for 0x004F6AE0 Graphics::MaterialSemantic::AddCategories. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Graphics {
struct MaterialSemantic {
    int pad0[12];
    unsigned int categoriesLow;
    unsigned int categoriesHigh;
    void AddCategories(unsigned int low, unsigned int high);
};
}

// FUNCTION: 0x004F6AE0
void Graphics::MaterialSemantic::AddCategories(unsigned int low, unsigned int high)
{
    categoriesLow |= low;
    categoriesHigh |= high;
}

// Candidate for 0x005182C0 GUI::ScaleformManager::ClearTextureList1F4. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace General { class SafePointer; }

namespace std {
template<class T> struct vector {
    void Clear(bool keepCapacity);
};
}

namespace GUI {
class ScaleformManager {
public:
    int pad0[0x1f4 / 4];
    std::vector<General::SafePointer> iconAtlasTextures;
    void ClearTextureList1F4();
};
}

// FUNCTION: 0x005182C0
void GUI::ScaleformManager::ClearTextureList1F4() {
    iconAtlasTextures.Clear(false);
}

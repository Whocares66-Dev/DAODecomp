#include "Math/CollisionOutputParameter.h"  // verified class header (tools/adopt.py)
struct Stub {
    unsigned int GetDword_0x0();
};

namespace Math {

}

namespace std {
    template<class T>
    struct vector {
        bool empty();
    };
}

namespace Graphics {
    struct MaterialObject {
        std::vector<Math::CollisionOutputParameter>* GetDeclaredTextures();
    };

    class MaterialObjectInstance {
    public:
        int HasTextureParameters();
    };
}

// FUNCTION: 0x004F2990
int Graphics::MaterialObjectInstance::HasTextureParameters()
{
    Stub* s = (Stub*)((char*)this + 4);
    MaterialObject* obj = (MaterialObject*)s->GetDword_0x0();
    std::vector<Math::CollisionOutputParameter>* v = obj->GetDeclaredTextures();
    return !v->empty();
}

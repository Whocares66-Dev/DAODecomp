#include "Math/VectorUA4f.h"
namespace std { struct wstring { int pad[7]; wstring(); ~wstring(); }; }
namespace Math { class Vector4f { public: static void* Zero(); }; }
class TintBlock { public: std::wstring name; int colourStorage[40]; TintBlock(); };
// FUNCTION: 0x00748280
TintBlock::TintBlock() {
 ((Math::VectorUA4f*)colourStorage)[0].Math::VectorUA4f::VectorUA4f(((Math::VectorUA4f*)colourStorage)[1].Math::VectorUA4f::VectorUA4f(Math::Vector4f::Zero()));
 ((Math::VectorUA4f*)colourStorage)[2].Math::VectorUA4f::VectorUA4f(((Math::VectorUA4f*)colourStorage)[5].Math::VectorUA4f::VectorUA4f(((Math::VectorUA4f*)colourStorage)[4].Math::VectorUA4f::VectorUA4f(((Math::VectorUA4f*)colourStorage)[3].Math::VectorUA4f::VectorUA4f(&Math::VectorUA4f(1.f,1.f,1.f,1.f)))));
 ((Math::VectorUA4f*)colourStorage)[6].Math::VectorUA4f::VectorUA4f(((Math::VectorUA4f*)colourStorage)[9].Math::VectorUA4f::VectorUA4f(((Math::VectorUA4f*)colourStorage)[8].Math::VectorUA4f::VectorUA4f(((Math::VectorUA4f*)colourStorage)[7].Math::VectorUA4f::VectorUA4f(&Math::VectorUA4f(1.f,1.f,1.f,1.f)))));
}

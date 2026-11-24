#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)
#include <string>
template<> std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t>&);
template<> std::basic_string<wchar_t>::~basic_string();


class TintBlock {
public:
    std::wstring name;
    int colourStorage[40]; // Storage for ten vectors, constructed explicitly below.
    TintBlock(const TintBlock& src);
};

// FUNCTION: 0x0069EC70
TintBlock::TintBlock(const TintBlock& src) : name(src.name)
{
    ((Math::VectorUA4f*)colourStorage)[0].Math::VectorUA4f::VectorUA4f(((const Math::VectorUA4f*)src.colourStorage)[0]);
    ((Math::VectorUA4f*)colourStorage)[1].Math::VectorUA4f::VectorUA4f(((const Math::VectorUA4f*)src.colourStorage)[1]);
    ((Math::VectorUA4f*)colourStorage)[2].Math::VectorUA4f::VectorUA4f(((const Math::VectorUA4f*)src.colourStorage)[2]);
    ((Math::VectorUA4f*)colourStorage)[3].Math::VectorUA4f::VectorUA4f(((const Math::VectorUA4f*)src.colourStorage)[3]);
    ((Math::VectorUA4f*)colourStorage)[4].Math::VectorUA4f::VectorUA4f(((const Math::VectorUA4f*)src.colourStorage)[4]);
    ((Math::VectorUA4f*)colourStorage)[5].Math::VectorUA4f::VectorUA4f(((const Math::VectorUA4f*)src.colourStorage)[5]);
    ((Math::VectorUA4f*)colourStorage)[6].Math::VectorUA4f::VectorUA4f(((const Math::VectorUA4f*)src.colourStorage)[6]);
    ((Math::VectorUA4f*)colourStorage)[7].Math::VectorUA4f::VectorUA4f(((const Math::VectorUA4f*)src.colourStorage)[7]);
    ((Math::VectorUA4f*)colourStorage)[8].Math::VectorUA4f::VectorUA4f(((const Math::VectorUA4f*)src.colourStorage)[8]);
    ((Math::VectorUA4f*)colourStorage)[9].Math::VectorUA4f::VectorUA4f(((const Math::VectorUA4f*)src.colourStorage)[9]);
}



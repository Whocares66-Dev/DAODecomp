#include <intrin.h>
namespace std {
struct wstring {
    wchar_t buf[8];
    int pad1;
    unsigned size;
    unsigned res;
    wstring substr(unsigned pos, unsigned count);
    ~wstring();
};
}

class String {
public:
    int WideToLongSigned();
};

namespace ECBase {
class ECString : public std::wstring {
public:
    bool EqualsNoCase(const wchar_t* s);
};

template <class T>
class ECDynArray {
public:
    static T s_default;
    int pad0;
    T* first;
    T* last;
    unsigned size() const { return first ? last - first : 0; }
    T& operator[](unsigned i) { if (i < size()) { _ReadBarrier(); return first[i]; } return s_default; }
};
}

#include "Graphics/VertexStreamMask.h"
namespace Graphics {

class MaterialPass {
public:
    char pad0[0xe0];
    VertexStreamMask vertexStreamMask;
    void SetRequiredStreams(void* names);
};
}

// FUNCTION: 0x00503D80
void Graphics::MaterialPass::SetRequiredStreams(void* names)
{
    ECBase::ECDynArray<ECBase::ECString>* arr = (ECBase::ECDynArray<ECBase::ECString>*)names;
    ECBase::ECString* s;

    unsigned count = arr->size();
    while (count) {
        --count;
        s = &(*arr)[count];

            if (s->EqualsNoCase(L"POSITION"))
                vertexStreamMask.AddUsage(0);
            else if (s->EqualsNoCase(L"BLENDWEIGHT"))
                vertexStreamMask.AddUsage(1);
            else if (s->EqualsNoCase(L"BLENDINDICES"))
                vertexStreamMask.AddUsage(2);
            else if (s->EqualsNoCase(L"NORMAL"))
                vertexStreamMask.AddUsage(3);
            else if (s->EqualsNoCase(L"PSIZE"))
                vertexStreamMask.AddUsage(4);
            else if (s->EqualsNoCase(L"TANGENT"))
                vertexStreamMask.AddUsage(6);
            else if (s->EqualsNoCase(L"BINORMAL"))
                vertexStreamMask.AddUsage(7);
            else if (s->EqualsNoCase(L"TESSFACTOR"))
                vertexStreamMask.AddUsage(8);
            else if (s->EqualsNoCase(L"POSITIONT"))
                vertexStreamMask.AddUsage(9);
            else if (s->EqualsNoCase(L"FOG"))
                vertexStreamMask.AddUsage(0xb);
            else if (s->EqualsNoCase(L"DEPTH"))
                vertexStreamMask.AddUsage(0xc);
            else if (s->EqualsNoCase(L"SAMPLE"))
                vertexStreamMask.AddUsage(0xd);
            else {
                bool c = ((ECBase::ECString&)((std::wstring*)s)->substr(0, 5)).EqualsNoCase(L"COLOR");
                if (c) {
                    std::wstring b = ((std::wstring*)s)->substr(5, 0xffffffff);
                    int v = 0;
                    if (b.size > 0)
                        v = ((String*)&b)->WideToLongSigned();
                    vertexStreamMask.AddColor(v);
                } else {
                    bool d = ((ECBase::ECString&)((std::wstring*)s)->substr(0, 8)).EqualsNoCase(L"TEXCOORD");
                    if (d) {
                        std::wstring b = ((std::wstring*)s)->substr(8, 0xffffffff);
                        int v = 0;
                        if (b.size > 0)
                            v = ((String*)&b)->WideToLongSigned();
                        vertexStreamMask.AddTexCoord(v);
                    }
                }
            }
    }
}





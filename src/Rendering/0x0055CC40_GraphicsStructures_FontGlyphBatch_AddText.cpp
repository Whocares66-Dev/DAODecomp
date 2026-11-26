#include "Graphics/GraphicsDriver.h"
namespace std {
struct wstring {
    int unk0;
    union { wchar_t buffer[8]; const wchar_t* ptr; };
    unsigned size, capacity;

    const wchar_t* c_str() const { return capacity >= 8 ? ptr : buffer; }
};
}

namespace GraphicsStructures {
struct __declspec(align(16)) Vector4f {
    union {
        struct { float x, y, z, w; };
        struct { unsigned ix, iy, iz, iw; };
    };

    Vector4f(float x, float y, float z, float w) : x(x), y(y), z(z), w(w) {}
    __forceinline Vector4f& operator=(const Vector4f& other) {
        if (this != &other) {
            ix = other.ix;
            iy = other.iy;
            iz = other.iz;
            iw = other.iw;
        }
        return *this;
    }
};

struct FontVertex {
    Vector4f position;
    unsigned color;
    float u, v;
    __forceinline void Set(float x, float y, float u, float v, unsigned color) {
        position = Vector4f(x, y, 0.9f, 1.0f);
        this->color = color;
        this->u = u;
        this->v = v;
    }
};

class FontGlyphBatch {
public:
    std::wstring name;
    int unk1C;
    void* unk20;
    void* unk24;
    void* unk28;
    unsigned unk2c, unk30, unk34;
    float glyphRects[128][4];
    unsigned unk838;
    int unk83c, unk840;
    Graphics::GraphicsDriver* unk844;
    int unk848;
    FontVertex* unk84c;

    bool AddText(const std::wstring* text, int x, int y, const float* color);
};
}

// FUNCTION: 0x0055CC40
bool GraphicsStructures::FontGlyphBatch::AddText(const std::wstring* text, int x, int y, const float* color)
{
    if (unk2c + text->size * 6 >= 0x6000)
        return false;
    if (text->size == 0)
        return false;

    float penY = (float)y;
    unsigned packed = unk844->PackColor(color);
    float penX = (float)x - unk838;
    const float startX = penX;
    unsigned triangles = 0;
    const wchar_t* cursor = text->c_str();
    FontVertex* out = unk84c + unk2c;
    if (*cursor) {
        unsigned vertices = 0;
        do {
            wchar_t ch = *cursor++;
            if (ch == L'\n') {
                penX = startX;
                penY += (glyphRects[32][3] - glyphRects[32][1]) * unk34;
            }
            if ((ch - 32) < 0 || (ch - 32) >= 96)
                continue;

            float u1 = glyphRects[ch][0], v1 = glyphRects[ch][1];
            float u2 = glyphRects[ch][2], v2 = glyphRects[ch][3];
            float width = (u2 - u1) * unk30;
            float height = (v2 - v1) * unk34;
            if (ch != L' ') {
                out->Set((float)(penX + 0.0 - 0.5), (float)(penY + height - 0.5), u1, v2, packed);
                ++out;
                out->Set((float)(penX + 0.0 - 0.5), (float)(penY + 0.0 - 0.5), u1, v1, packed);
                ++out;
                out->Set((float)(penX + width - 0.5), (float)(penY + height - 0.5), u2, v2, packed);
                ++out;
                out->Set((float)(penX + width - 0.5), (float)(penY + 0.0 - 0.5), u2, v1, packed);
                ++out;
                out->Set((float)(penX + width - 0.5), (float)(penY + height - 0.5), u2, v2, packed);
                ++out;
                out->Set((float)(penX + 0.0 - 0.5), (float)(penY + 0.0 - 0.5), u1, v1, packed);
                ++out;
                triangles += 2;
                vertices += 6;
                if (vertices > 0x5ffa)
                    break;
            }
            penX += width - (2 * unk838);
        } while (*cursor);
    }
    unk2c += triangles * 3;
    return true;
}

#include "GRefCountBaseImpl.h" // verified class header (tools/adopt.py)
#include <intrin.h>

template <typename T> T TwipsToPixels(T x);
template <typename T> T PixelsToTwips(T x);
struct GRectF
{
    float l, t, r, b;
    __forceinline float Width() const
    {
        return r - l;
    }
    __forceinline float Height() const
    {
        return b - t;
    }
};
struct GMatrix2D
{
    float M[2][3];
    __forceinline GMatrix2D(float a, float b, float c, float d, float e, float f)
    {
        M[0][0] = a;
        M[0][1] = b;
        M[0][2] = c;
        M[1][0] = d;
        M[1][1] = e;
        M[1][2] = f;
    }

    __forceinline GMatrix2D &operator=(const GMatrix2D &other)
    {
        M[0][0] = other.M[0][0];
        M[0][1] = other.M[0][1];
        M[0][2] = other.M[0][2];
        M[1][0] = other.M[1][0];
        M[1][1] = other.M[1][1];
        M[1][2] = other.M[1][2];
        return *this;
    }

    __forceinline void Scale(float x, float y)
    {
        M[0][0] *= x;
        M[0][1] *= x;
        M[0][2] *= x;
        M[1][0] *= y;
        for (int column = 1; column < 3; ++column)
            M[1][column] *= y;
    }

    __forceinline void Translate(float x, float y)
    {
        M[0][2] += x;
        M[1][2] += y;
    }
};

// The matched viewport setter at 0x00956A20 calls this on GFxMovieRoot.
// Matched definitions at 0x0091A9C0 and 0x0091BA30 establish this chain.
struct GFxMovieDataDef
{
    struct LoadTaskData
    {
        char pad0[0x2c];
        float l, t, r, b;
    };
    char pad0[0x1c];
    LoadTaskData *load;
};
struct GFxMovieDefImpl
{
    struct BindTaskData
    {
        char pad0[0x10];
        GFxMovieDataDef *data;
    };
    char pad0[0x1c];
    BindTaskData *bind;
};
class GFxMovieRoot
{
  public:
    char pad0[0x28];
    GFxMovieDefImpl *movieDef;
    char pad2c[0x14];
    int x, y, w, h;
    char pad50[0x10];
    float scale, aspect;
    char pad68[4];
    float inv, sx, sy, tx, ty;
    int mode, align;
    float l, t, r, b;
    char pad98[0x10];
    GMatrix2D matrix;
    char padc0[0x90a];
    bool dirty;
    void UpdateViewport();
};
// Updates viewport bounds, scale and transform.
// From src/ThirdParty_Scaleform/0x0094FB80_FUN_0094FB80.cpp
// FUNCTION: 0x0094FB80
void GFxMovieRoot::UpdateViewport()
{
    GRectF old;
    old.l = l;
    old.t = t;
    old.r = r;
    old.b = b;
    float oldtx = tx, oldty = ty, oldsx = sx, oldsy = sy, oldinv = inv;
    GFxMovieDefImpl *current = movieDef;
    if (current)
    {
        GRectF viewport;
        int ix = x;
        viewport.l = PixelsToTwips<float>((float)ix);
        int iy = y;
        viewport.t = PixelsToTwips<float>((float)iy);
        viewport.r = PixelsToTwips<float>((float)(w + ix));
        viewport.b = PixelsToTwips<float>((float)(h + iy));
        float width = viewport.Width(), height = viewport.Height();
        GFxMovieDataDef::LoadTaskData *rect = current->bind->data->load;
        GRectF movie;
        movie.l = rect->l;
        movie.r = rect->r;
        float rw = movie.Width();
        movie.t = rect->t;
        movie.b = rect->b;
        float rh = movie.Height();
        float zero = 0.0f;
        switch (mode)
        {
        case 0: {
            float scaledw = aspect * width * scale;
            float scaledh = height * scale;
            switch (align)
            {
            case 0:
                l = (float)PixelsToTwips<int>((int)TwipsToPixels<float>(rw * 0.5 - scaledw * 0.5));
                t = (float)PixelsToTwips<int>((int)TwipsToPixels<float>(rh * 0.5 - scaledh * 0.5));
                break;
            case 5:
                l = 0.0f;
                t = 0.0f;
                break;
            case 1:
                l = (float)PixelsToTwips<int>((int)TwipsToPixels<float>(rw * 0.5 - scaledw * 0.5));
                t = 0.0f;
                break;
            case 6:
                l = rw - scaledw;
                t = 0.0f;
                break;
            case 7:
                l = zero;
                t = rh - scaledh;
                break;
            case 2:
                l = (float)PixelsToTwips<int>((int)TwipsToPixels<float>(rw * 0.5 - scaledw * 0.5));
                t = rh - scaledh;
                break;
            case 8:
                l = rw - scaledw;
                t = rh - scaledh;
                break;
            case 3:
                l = 0.0f;
                t = (float)PixelsToTwips<int>((int)TwipsToPixels<float>(rh * 0.5 - scaledh * 0.5));
                break;
            case 4:
                l = rw - scaledw;
                t = (float)PixelsToTwips<int>((int)TwipsToPixels<float>(rh * 0.5 - scaledh * 0.5));
                break;
            }
            r = scaledw + l;
            b = t + scaledh;
            tx = TwipsToPixels<float>(l);
            ty = TwipsToPixels<float>(t);
            sx = aspect * scale;
            sy = scale;
            break;
        }
        case 1:
        case 3: {
            float aw = aspect * width;
            if ((mode == 1 && aw / rw < height / rh) || (mode == 3 && aw / rw > height / rh))
            {
                float nh = rw * height / aw;
                l = 0.0f;
                t = rh * 0.5 - nh * 0.5;
                r = (volatile float &)l + rw;
                b = nh + (volatile float &)t;
                tx = 0.0f;
                ty = TwipsToPixels<float>((volatile float &)t);
                sx = width != 0.0f ? rw / width : 0.0f;
                sy = sx / aspect;
            }
            else
            {
                float nw = aw * rh / height;
                l = rw * 0.5 - nw * 0.5;
                t = 0.0f;
                r = (volatile float &)l + nw;
                b = rh + (volatile float &)t;
                tx = TwipsToPixels<float>((volatile float &)l);
                ty = 0.0f;
                sy = height != 0.0f ? rh / height : 0.0f;
                sx = sy * aspect;
            }
            break;
        }
        case 2:
            t = 0.0f;
            l = 0.0f;
            r = (volatile float &)l + rw;
            b = (volatile float &)t + rh;
            ty = 0.0f;
            tx = 0.0f;
            sx = width != 0.0f ? (float)((volatile float &)r - (volatile float &)l) / width : 0.0f;
            sy = height != 0.0f ? (float)((volatile float &)b - (volatile float &)t) / height : 0.0f;
            break;
        }
        float isx = 1.0f / sx, isy = 1.0f / sy;
        inv = isy < isx ? isx : isy;
    }
    else
    {
        tx = ty = 0.0f;
        sx = sy = 1.0f;
        inv = TwipsToPixels<float>(20.0f);
    }
    matrix = GMatrix2D(1.0f, 0.0f, -l, 0.0f, 1.0f, -t);
    float xs = (float)w / (float)(r - l), ys = (float)h / (float)(this->b - t);
    matrix.Scale(xs, ys);
    matrix.Translate((float)x, (float)y);
    if (old.l != l || old.r != r || old.t != t || old.b != this->b || oldtx != tx || oldty != ty || oldsx != sx ||
        oldsy != sy || oldinv != inv)
        dirty = true;
}

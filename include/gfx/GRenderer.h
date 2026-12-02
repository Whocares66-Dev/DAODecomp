#ifndef INC_GRENDERER_H
#define INC_GRENDERER_H

#include "GTypes.h"
#include "GAtomic.h"
#include "GRefCount.h"
#include "GColor.h"
#include "GMatrix2D.h"
#include "GTypes2DF.h"
#include "GImage.h"

class GRenderer;
class GViewport;
class GTexture;
class GImageInfoBase;
class GImageInfo;

class GViewport
{
  public:
    SInt BufferWidth, BufferHeight;
    SInt Left, Top;
    SInt Width, Height;
    SInt ScissorLeft, ScissorTop;
    SInt ScissorWidth, ScissorHeight;
    Float Scale, AspectRatio;
    UInt Flags;

    enum
    {
        View_IsRenderTexture = 1,

        View_AlphaComposite = 2,
        View_UseScissorRect = 4,
        View_RenderTextureAlpha = View_IsRenderTexture | View_AlphaComposite,
    };

    GViewport()
    {
        BufferWidth = 0;
        BufferHeight = 0;
        Left = Top = 0;
        Width = Height = 1;
        ScissorLeft = ScissorTop = ScissorWidth = ScissorHeight = 0;
        Flags = 0;
        Scale = AspectRatio = 1.0f;
    }
    GViewport(SInt bwArg, SInt bhArg, SInt leftArg, SInt topArg, SInt wArg, SInt hArg, SInt scleftArg, SInt sctopArg,
              SInt scwArg, SInt schArg, UInt flagsArg = 0)
    {
        BufferWidth = bwArg;
        BufferHeight = bhArg;
        Left = leftArg;
        Top = topArg;
        Width = wArg;
        Height = hArg;
        Flags = flagsArg | View_UseScissorRect;
        Scale = AspectRatio = 1.0f;
        SetScissorRect(scleftArg, sctopArg, scwArg, schArg);
    }
    GViewport(SInt bwArg, SInt bhArg, SInt leftArg, SInt topArg, SInt wArg, SInt hArg, SInt scleftArg, SInt sctopArg,
              SInt scwArg, SInt schArg, Float scaleArg, Float ratioArg, UInt flagsArg = 0)
    {
        BufferWidth = bwArg;
        BufferHeight = bhArg;
        Left = leftArg;
        Top = topArg;
        Width = wArg;
        Height = hArg;
        Flags = flagsArg | View_UseScissorRect;
        Scale = scaleArg;
        AspectRatio = ratioArg;
        SetScissorRect(scleftArg, sctopArg, scwArg, schArg);
    }
    GViewport(SInt bwArg, SInt bhArg, SInt leftArg, SInt topArg, SInt wArg, SInt hArg, UInt flagsArg = 0)
    {
        BufferWidth = bwArg;
        BufferHeight = bhArg;
        Left = leftArg;
        Top = topArg;
        Width = wArg;
        Height = hArg;
        Flags = flagsArg;
        ScissorLeft = ScissorTop = ScissorWidth = ScissorHeight = 0;
        Scale = AspectRatio = 1.0f;
    }
    GViewport(const GViewport &srcArg)
    {
        BufferWidth = srcArg.BufferWidth;
        BufferHeight = srcArg.BufferHeight;
        Left = srcArg.Left;
        Top = srcArg.Top;
        Width = srcArg.Width;
        Height = srcArg.Height;
        Flags = srcArg.Flags;
        ScissorLeft = srcArg.ScissorLeft;
        ScissorTop = srcArg.ScissorTop;
        ScissorWidth = srcArg.ScissorWidth;
        ScissorHeight = srcArg.ScissorHeight;
        Scale = srcArg.Scale;
        AspectRatio = srcArg.AspectRatio;
    }

    void SetScissorRect(SInt scleftArg, SInt sctopArg, SInt scwArg, SInt schArg)
    {
        ScissorLeft = scleftArg;
        ScissorTop = sctopArg;
        ScissorWidth = scwArg;
        ScissorHeight = schArg;
        Flags |= View_UseScissorRect;
    }
};

class GTexture : public GNewOverrideBase
{
  private:
    GAtomicInt<SInt32> RefCount;

  public:
    GTexture()
    {
        RefCount.Value = 1;
    }
    virtual ~GTexture()
    {
    }

    inline void AddRef()
    {
        RefCount.Increment_NoSync();
    }
    inline void Release()
    {
        if ((RefCount.ExchangeAdd_Acquire(-1) - 1) == 0)
        {
            delete this;
        }
    }
    inline bool AddRef_NotZero()
    {
        while (1)
        {
            SInt32 refCountVar = RefCount;
            if (refCountVar == 0)
                return 0;
            if (RefCount.CompareAndSet_NoSync(refCountVar, refCountVar + 1))
                break;
        }
        return 1;
    }

    typedef void *Handle;

    virtual bool InitTexture(GImageBase *pim, int targetWidth = 0, int targetHeight = 0) = 0;

    virtual bool InitTextureFromFile(const char *pfilename, int targetWidth = 0, int targetHeight = 0) = 0;

    virtual bool InitTexture(int width, int height, GImage::ImageFormat format, int mipmaps, int targetWidth = 0,
                             int targetHeight = 0) = 0;

    struct UpdateRect
    {
        GPoint<int> dest;
        GRect<int> src;
    };
    virtual void Update(int level, int n, const UpdateRect *rects, const GImageBase *pim) = 0;

    virtual GRenderer *GetRenderer() const = 0;
    virtual bool IsDataValid() const = 0;

    virtual Handle GetUserData() const = 0;
    virtual void SetUserData(Handle hdata) = 0;

    class ChangeHandler
    {
      public:
        virtual ~ChangeHandler()
        {
        }

        enum EventType
        {

            Event_DataChange,

            Event_DataLost,

            Event_RendererReleased,
        };

        virtual void OnChange(GRenderer *rendererArg, EventType changeTypeArg)
        {
            GUNUSED2(rendererArg, changeTypeArg);
        }

        virtual bool Recreate(GRenderer *rendererArg)
        {
            GUNUSED(rendererArg);
            return 0;
        }
    };

    virtual void AddChangeHandler(ChangeHandler *phandler) = 0;
    virtual void RemoveChangeHandler(ChangeHandler *phandler) = 0;

    // The renderer calls these on textures with GTextureImplNode handler storage.
    void CallOnChange(int event); // 0x00A27620
    bool CallRecreate();          // 0x00A27680
};

template <typename T> T TwipsToPixels(T x)
{
    return T((x) / T(20.));
}
template <typename T> T PixelsToTwips(T x)
{
    return T((x)*T(20.));
}

inline GRectF TwipsToPixels(const GRectF &xArg)
{
    return GRectF(TwipsToPixels(xArg.Left), TwipsToPixels(xArg.Top), TwipsToPixels(xArg.Right),
                  TwipsToPixels(xArg.Bottom));
}

inline GRectF PixelsToTwips(const GRectF &xArg)
{
    return GRectF(PixelsToTwips(xArg.Left), PixelsToTwips(xArg.Top), PixelsToTwips(xArg.Right),
                  PixelsToTwips(xArg.Bottom));
}

#define GFC_TWIPS_TO_PIXELS(x) TwipsToPixels(Float(x))
#define GFC_PIXELS_TO_TWIPS(x) PixelsToTwips(Float(x))

class GRenderer : public GRefCountBase<GRenderer>
{
  public:
    virtual ~GRenderer();

    typedef GPointF Point;
    typedef GRectF Rect;
    typedef GMatrix2D Matrix;
    typedef void *Handle;

    // Data a movie clip hands the renderer around its display (rendererString,
    // rendererFloat): 12 bytes, at +0x08 of GFxSprite::UserDataHolder.
    struct UserData
    {
        enum
        {
            Data_None = 0,
            Data_String = 1,
            Data_Float = 2
        };
        const char *pString; // +0x00
        Float *pFloat;       // +0x04
        UByte Flags;         // +0x08

        UserData() : pString(0), pFloat(0), Flags(Data_None)
        {
        }
    };

    enum BlendType
    {
        Blend_None = 0,
        Blend_Normal = 1,
        Blend_Layer = 2,
        Blend_Multiply = 3,
        Blend_Screen = 4,
        Blend_Lighten = 5,
        Blend_Darken = 6,
        Blend_Difference = 7,
        Blend_Add = 8,
        Blend_Subtract = 9,
        Blend_Invert = 10,
        Blend_Alpha = 11,
        Blend_Erase = 12,
        Blend_Overlay = 13,
        Blend_HardLight = 14,
    };

    enum ResizeImageType
    {
        ResizeRgbToRgb,
        ResizeRgbaToRgba,
        ResizeRgbToRgba,
        ResizeGray,
    };

    enum VertexFormat
    {
        Vertex_None = 0,
        Vertex_XY16i = 1,
        Vertex_XY32f = 2,

        Vertex_XY16iC32 = 3,
        Vertex_XY16iCF32 = 4,
        Vertex_XYUVUV32fCF32 = 5,
        Vertex_XY32fCF32 = 6,
        Vertex_XYUV32fCF32 = 7,
    };

    enum IndexFormat
    {
        Index_None = 0,
        Index_16 = 1,
        Index_32 = 2,
    };

    enum RenderCapBits
    {
        Cap_CacheDataUse = 0x00000001,
        Cap_Index16 = 0x00000004,
        Cap_Index32 = 0x00000008,
        Cap_RenderStats = 0x00000010,

        Cap_FillGouraud = 0x00000100,
        Cap_FillGouraudTex = 0x00000200,

        Cap_CxformAdd = 0x00001000,

        Cap_NestedMasks = 0x00002000,

        Cap_CanLoseData = 0x00010000,

        Cap_KeepVertexData = 0x00020000,

        Cap_NoTexOverwrite = 0x00040000,

        Cap_ThreadedTextureCreation = 0x00100000
    };

    struct RenderCaps
    {
        UInt32 CapBits;
        UInt32 VertexFormats;
        UInt32 BlendModes;
        UInt32 MaxTextureSize;
    };

    class Stats
    {
      public:
        UInt Triangles;
        UInt Lines;
        UInt Primitives;

        Stats()
        {
            Clear();
        }
        void Clear()
        {
            Triangles = 0;
            Lines = 0;
            Primitives = 0;
        }
    };

    class CacheProvider;

    enum CachedDataType
    {
        Cached_Vertex = 1,
        Cached_Index = 2,
        Cached_BitmapList = 3
    };

    class CachedData
    {
        friend class CacheProvider;

        GRenderer *pRenderer;

        Handle hData;

      public:
        GINLINE CachedData();
        GINLINE ~CachedData();

        GINLINE GRenderer *GetRenderer() const
        {
            return pRenderer;
        }

        GINLINE Handle GetRendererData() const
        {
            return hData;
        }
        GINLINE void SetRendererData(Handle h)
        {
            hData = h;
        }

        GINLINE void ReleaseData(CachedDataType type);

        GINLINE void ReleaseDataByRenderer();
    };

    class CacheProvider
    {
        friend class GFxCachedStroke;
        friend class GFxMesh;

        CachedData *pData;
        bool DiscardSharedData;

      public:
        GINLINE CacheProvider(CachedData *pcache);
        GINLINE ~CacheProvider();

        GINLINE CachedData *GetCachedData(GRenderer *prenderer);

        GINLINE CachedData *CreateCachedData(GRenderer::CachedDataType type, GRenderer *prenderer,
                                             bool keepSharedData = 1);

        GINLINE bool CanDiscardData()
        {
            return DiscardSharedData;
        }
    };

#if defined(_XBOX)
    _DECLSPEC_ALIGN_16_
#endif
    class Cxform
    {
      public:
#if defined(_XBOX)
        union {
            Float M_[4][2];
            __vector4 r[2];
        };
#else
        Float M_[4][2];
#endif

        Cxform();
        void Concatenate(const Cxform &c);
        GColor Transform(const GColor in) const;

        void Format(char *pbuffer) const;

        void SetIdentity();
        bool IsIdentity() const;

        bool operator==(const Cxform &xArg) const
        {
            return M_[0][0] == xArg.M_[0][0] && M_[1][0] == xArg.M_[1][0] && M_[2][0] == xArg.M_[2][0] &&
                   M_[3][0] == xArg.M_[3][0] && M_[0][1] == xArg.M_[0][1] && M_[1][1] == xArg.M_[1][1] &&
                   M_[2][1] == xArg.M_[2][1] && M_[3][1] == xArg.M_[3][1];
        }
        static Cxform Identity;

        friend GRenderer::Cxform operator*(const GRenderer::Cxform &c1, const GRenderer::Cxform &c2);
    };

    virtual bool GetRenderCaps(RenderCaps *pcaps) = 0;

    virtual GTexture *CreateTexture() = 0;

    inline GTexture *CreateTextureFromImage(GImageBase *pim, int targetWidth, int targetHeight);

    inline GTexture *CreateTextureFromFile(const char *pfilename, int targetWidth = 0, int targetHeight = 0);

    virtual void BeginFrame()
    {
    }
    virtual void EndFrame()
    {
    }

    virtual void BeginDisplay(GColor backgroundColor, const GViewport &viewport, Float x0, Float x1, Float y0,
                              Float y1) = 0;
    virtual void EndDisplay() = 0;

    virtual void SetMatrix(const Matrix &m) = 0;
    virtual void SetUserMatrix(const Matrix &m) = 0;
    virtual void SetCxform(const Cxform &cx) = 0;

    virtual void PushBlendMode(BlendType mode) = 0;

    virtual void PopBlendMode() = 0;

    // The game's renderer has two more slots here (0x30, 0x34), with default
    // bodies: a movie clip brackets its display list with them when it carries
    // user data (rendererString / rendererFloat).
    virtual void PushUserData(const UserData *)
    {
    }
    virtual void PopUserData()
    {
    }

    virtual void SetVertexData(const void *pvertices, int numVertices, VertexFormat vf, CacheProvider *pcache = 0) = 0;

    virtual void SetIndexData(const void *pindices, int numIndices, IndexFormat idxf, CacheProvider *pcache = 0) = 0;

    virtual void ReleaseCachedData(CachedData *pdata, CachedDataType type) = 0;

    virtual void DrawIndexedTriList(int baseVertexIndex, int minVertexIndex, int numVertices, int startIndex,
                                    int triangleCount) = 0;

    virtual void DrawLineStrip(int baseVertexIndex, int lineCount) = 0;

    enum BitmapWrapMode
    {
        Wrap_Repeat,
        Wrap_Clamp
    };
    enum BitmapSampleMode
    {
        Sample_Point,
        Sample_Linear
    };

    struct FillTexture
    {
        GTexture *pTexture;
        Matrix TextureMatrix;
        BitmapWrapMode WrapMode;
        BitmapSampleMode SampleMode;
    };

    virtual void LineStyleDisable() = 0;
    virtual void LineStyleColor(GColor color) = 0;

    virtual void FillStyleDisable() = 0;
    virtual void FillStyleColor(GColor color) = 0;
    virtual void FillStyleBitmap(const FillTexture *pfill) = 0;

    GINLINE void FillStyleBitmap(GTexture *pti, const Matrix &m, BitmapWrapMode wm, BitmapSampleMode sm)
    {
        FillTexture ft;
        ft.pTexture = pti;
        ft.TextureMatrix = m;
        ft.WrapMode = wm;
        ft.SampleMode = sm;
        FillStyleBitmap(&ft);
    }

#ifdef GFC_OS_PSP
    struct VertexXY16i
    {
        SInt16 x;
        SInt16 y;
        SInt16 z;

        VertexXY16i()
        {
            z = 0;
        }
    };
#else
    struct VertexXY16i
    {
        SInt16 x;
        SInt16 y;
    };
#endif

#ifdef GFC_OS_PSP
    struct VertexXY16iC32
    {
        enum
        {
            VFormat = Vertex_XY16iC32
        };
        UInt32 Color;
        SInt16 x, y, z;
        SInt16 filler;
    };
#else
    struct VertexXY16iC32
    {
        enum
        {
            VFormat = Vertex_XY16iC32
        };
        SInt16 x, y;
        UInt32 Color;
    };
#endif

    struct VertexXY16iCF32
    {
        enum
        {
            VFormat = Vertex_XY16iCF32
        };
        SInt16 x, y;
        UInt32 Color;
        UInt32 Factors;
    };

    struct VertexXYUVUV32fCF32
    {
        enum
        {
            VFormat = Vertex_XYUVUV32fCF32
        };
        Float x, y;
        Float u, v;
        Float u1, v1;
        UInt32 Color;
        UInt32 Factors;
    };

    struct VertexXYUV32fCF32
    {
        enum
        {
            VFormat = Vertex_XYUV32fCF32
        };
        Float x, y;
        Float u, v;
        UInt32 Color;
        UInt32 Factors;
    };

    struct VertexXY32fCF32
    {
        enum
        {
            VFormat = Vertex_XY32fCF32
        };
        Float x, y;
        UInt32 Color;
        UInt32 Factors;
    };

    enum GouraudFillType
    {
        GFill_Color,
        GFill_1Texture,
        GFill_1TextureColor,
        GFill_2Texture,
        GFill_2TextureColor,
        GFill_3Texture,
    };

    virtual void FillStyleGouraud(GouraudFillType fillType, const FillTexture *ptexture0 = 0,
                                  const FillTexture *ptexture1 = 0, const FillTexture *ptexture2 = 0) = 0;

    struct BitmapDesc
    {
        Rect Coords;
        Rect TextureCoords;
        GColor Color;
    };

    virtual void DrawBitmaps(BitmapDesc *pbitmapList, int listSize, int startIndex, int count, const GTexture *pti,
                             const Matrix &m, CacheProvider *pcache = 0) = 0;

    enum SubmitMaskMode
    {
        Mask_Clear,
        Mask_Increment,
        Mask_Decrement
    };

    virtual void BeginSubmitMask(SubmitMaskMode maskMode = Mask_Clear) = 0;
    virtual void EndSubmitMask() = 0;
    virtual void DisableMask() = 0;

    virtual void GetRenderStats(Stats *pstats, bool resetStats = 0) = 0;

    virtual void ReleaseResources() = 0;

    class EventHandler
    {
      public:
        virtual ~EventHandler()
        {
        }

        enum EventType
        {

            Event_EndFrame,

            Event_RendererReleased,
        };

        virtual void OnEvent(GRenderer *rendererArg, EventType changeTypeArg)
        {
            GUNUSED2(rendererArg, changeTypeArg);
        }

        // 0x009724D0: the compiler-made deleting destructor, matched as a function
        // of its own.
    };

    virtual bool AddEventHandler(EventHandler *handlerArg)
    {
        GUNUSED(handlerArg);
        return 0;
    }
    virtual void RemoveEventHandler(EventHandler *handlerArg)
    {
        GUNUSED(handlerArg);
    }

    static void GSTDCALL ResizeImage(UByte *pDst, int dstWidth, int dstHeight, int dstPitch, const UByte *pSrc,
                                     int srcWidth, int srcHeight, int srcPitch, ResizeImageType type);
};

struct StackData
{
    GMatrix2D stackMatrix;
    GRenderer::Cxform stackColor;
};
GRenderer::Cxform operator*(const GRenderer::Cxform &c1, const GRenderer::Cxform &c2);

inline GTexture *GRenderer::CreateTextureFromImage(GImageBase *imArg, int targetWidthArg, int targetHeightArg)
{
    GPtr<GTexture> texureVar = *CreateTexture();
    if (texureVar && texureVar->InitTexture(imArg, targetWidthArg, targetHeightArg))
    {
        texureVar->AddRef();
        return texureVar;
    }
    return 0;
}

inline GTexture *GRenderer::CreateTextureFromFile(const char *filenameArg, int targetWidthArg, int targetHeightArg)
{
    GPtr<GTexture> texureVar = *CreateTexture();
    if (texureVar && texureVar->InitTextureFromFile(filenameArg, targetWidthArg, targetHeightArg))
    {
        texureVar->AddRef();
        return texureVar;
    }
    return 0;
}

void GRenderer::CachedData::ReleaseData(GRenderer::CachedDataType typeArg)
{
    if (pRenderer)
        pRenderer->ReleaseCachedData(this, typeArg);
    ReleaseDataByRenderer();
}

void GRenderer::CachedData::ReleaseDataByRenderer()
{
    pRenderer = 0;
    hData = 0;
}

GRenderer::CachedData::CachedData()
{
    pRenderer = 0;
    hData = 0;
}
GRenderer::CachedData::~CachedData()
{
    GASSERT(pRenderer == 0);
}

GRenderer::CacheProvider::CacheProvider(CachedData *dataArg)
{
    pData = dataArg;
    DiscardSharedData = 0;
}
GRenderer::CacheProvider::~CacheProvider()
{
}

GRenderer::CachedData *GRenderer::CacheProvider::CreateCachedData(GRenderer::CachedDataType typeArg,
                                                                  GRenderer *rendererArg, bool keepSharedDataArg)
{
    GASSERT(rendererArg && (pData->pRenderer != rendererArg));
    if (pData->pRenderer != rendererArg)
        pData->ReleaseData(typeArg);
    pData->pRenderer = rendererArg;
    DiscardSharedData = !keepSharedDataArg;
    return pData;
}
GRenderer::CachedData *GRenderer::CacheProvider::GetCachedData(GRenderer *rendererArg)
{
    return (rendererArg && (rendererArg == pData->pRenderer)) ? pData : 0;
}

#endif

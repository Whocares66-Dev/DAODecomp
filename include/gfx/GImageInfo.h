#ifndef INC_GIMAGEINFO_H
#define INC_GIMAGEINFO_H

#include "GRenderer.h"

class GImageInfoBase;
class GImageInfo;

class GImage;

class GImageInfoBase : public GRefCountBase<GImageInfoBase>, public GTexture::ChangeHandler
{
  public:
    enum ImageInfoType
    {
        IIT_ImageInfo,
        IIT_Other
    };

    virtual UInt GetWidth() const = 0;
    virtual UInt GetHeight() const = 0;

    virtual GTexture *GetTexture(GRenderer *prenderer) = 0;

    virtual UInt GetImageInfoType() const
    {
        return IIT_Other;
    }
};

class GImageInfoBaseImpl : public GImageInfoBase
{
  protected:
    GPtr<GTexture> pTexture;

    GImageInfoBaseImpl()
    {
    }
    GImageInfoBaseImpl(GTexture *ptexture);

  public:
    ~GImageInfoBaseImpl();

    virtual GTexture *GetTexture(GRenderer *prenderer);

    virtual void OnChange(GRenderer *prenderer, EventType changeType);
};

class GImageInfo : public GImageInfoBaseImpl
{
  protected:
    GPtr<GImage> pImage;

    UInt TargetWidth, TargetHeight;

    bool ReleaseImage;

  public:
    GImageInfo(GImage *pimage = 0, bool releaseImage = false) throw();
    GImageInfo(GImage *pimage, UInt targetWidth, UInt targetHeight, bool releaseImage = false) throw();

    GImageInfo(GTexture *ptexture, UInt targetWidth, UInt targetHeight) throw();

    virtual ~GImageInfo();

    void SetImage(GImage *pimage);

    void SetImage(GImage *pimage, UInt targetWidth, UInt targetHeight);

    void SetTexture(GTexture *ptexture);

    void SetTexture(GTexture *ptexture, UInt targetWidth, UInt targetHeight);

    inline GImage *GetImage() const
    {
        return pImage;
    }

    virtual UInt GetWidth() const;
    virtual UInt GetHeight() const;
    virtual UInt GetImageInfoType() const
    {
        return IIT_ImageInfo;
    }
    virtual GTexture *GetTexture(GRenderer *prenderer);
    virtual void OnChange(GRenderer *prenderer, EventType changeType);
    virtual bool Recreate(GRenderer *prenderer);
};

#endif

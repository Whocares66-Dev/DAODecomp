#pragma once
#include <windows.h>
#include <new>
#include "GFxState.h"
#include "GFxLoaderForward.h"

class GFile;
class GFxLog;
class GFxJpegSupport;
class GFxPNGSupport;
class GImage;

struct Image;

struct ImageRequest;

struct ImageData
{
    int pad[4];
    int type;
    int unk14;
    char *path;
    unsigned short width, height;
};

class FileOpener
{
  public:
    virtual void vf0();
    virtual GFile *Open(char *);
};

struct RenderInfo
{
    int pad[5];
    GRenderer *renderer;
    int pad18[3];
    unsigned flags;
};

namespace GUI
{
struct ImageCreateInfo
{
    int type, mode, fileInfo;
    union {
        ImageData *data;
        GImage *image;
    };
    FileOpener *opener;
    RenderInfo *render;
    GFxLog *log;
    GFxJpegSupport *jpeg;
    GFxPNGSupport *png;
    bool flag;
};
} // namespace GUI
class GFxImageCreator : public GFxState
{
  public:
    __forceinline GFxImageCreator(bool keepImageBindDataArg = false)
        : GFxState(State_ImageCreator), KeepImageBindData(keepImageBindDataArg)
    {
    }
    bool IsKeepingImageData() const
    {
        return KeepImageBindData;
    }
    virtual void *CreateImage(GUI::ImageCreateInfo &ci); // new slot 1, matched, 0x0090C8B0
    // Decodes the image file of a given format (mode 3 loads a TGA as an alpha-only image).
    static GImage *LoadBuiltinImage(GFile *file, int type, int mode, GFxLog *log, GFxJpegSupport *jpeg,
                                    GFxPNGSupport *png);
    bool KeepImageBindData;
};

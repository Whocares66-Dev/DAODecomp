#pragma once
#define DAO_GFX_LAYER_DEFER  // GFxState.h must not complete the layer before this class is defined
#include <windows.h>
#include <new>
#include "GFxState.h"
#include "GFxLoaderForward.h"

class File;

class Log;

class JPEG;

class PNG;

struct Image;

struct ImageRequest;

struct ImageData { int pad[4]; int type; int unk14; char* path; unsigned short width, height; };

class FileOpener { public: virtual void vf0(); virtual File* Open(char*); };

struct RenderInfo { int pad[5]; GRenderer* renderer; int pad18[3]; unsigned flags; };

namespace GUI {
struct ImageCreateInfo { int type, mode, unk8; union { ImageData* data; GImage* image; }; FileOpener* opener; RenderInfo* render; Log* log; JPEG* jpeg; PNG* png; bool flag; };
}
class GFxImageCreator : public GFxState {
public:
    __forceinline GFxImageCreator(bool keepImageBindDataArg = false) : GFxState(State_ImageCreator), KeepImageBindData(keepImageBindDataArg) {}
    bool IsKeepingImageData() const { return KeepImageBindData; }
    virtual void* CreateImage(GUI::ImageCreateInfo& ci);  // new slot 1, matched, 0x0090C8B0
    bool KeepImageBindData;
};

// The loader layer is one unit for game code: any of its headers completes the others (GFxLoaderLayer.h).
#ifndef DAO_GFX_LAYER_ACTIVE
#include "GFxLoaderLayer.h"
#endif

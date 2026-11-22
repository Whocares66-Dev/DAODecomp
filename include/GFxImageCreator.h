#pragma once

#include <windows.h>
#include <new>
#include "GImageInfo.h"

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

class GFxState : public GRefCountBase<GFxState> { public: int unk10; virtual ~GFxState() throw(); };

class GFxImageCreator : public GFxState {
public:
    virtual void* CreateImage(GUI::ImageCreateInfo& ci);  // new slot 1, matched, 0x0090C8B0
    bool flag;
};


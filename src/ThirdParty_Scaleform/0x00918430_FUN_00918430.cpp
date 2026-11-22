#include "GFxResource.h"  // verified class header (tools/adopt.py)
inline GFxResource::~GFxResource() {}
class GFxSharedState { public: virtual ~GFxSharedState() throw() {} };
class Ctx { public: void FUN_00917D40(); };
class GFxMovieDefImpl : public GFxResource, public GFxSharedState {
public:
    void*** unk10; void*** unk14; void*** unk18; Ctx* unk1C;
    virtual ~GFxMovieDefImpl() throw();
    virtual void vfunction2(void* out);
    virtual int vf08();
};
// Destroys the movie definition and releases its four held objects.
// FUNCTION: 0x00918430
GFxMovieDefImpl::~GFxMovieDefImpl() throw() {
    unk1C->FUN_00917D40();
    if (unk1C) ((void (__fastcall *)(void*, int))((void***)unk1C)[2][1])(unk1C, 0);
    if (unk18) ((void (__fastcall *)(void*, int))unk18[2][1])(unk18, 0);
    if (unk14) ((void (__fastcall *)(void*, int))unk14[2][1])(unk14, 0);
    if (unk10) ((void (__fastcall *)(void*, int))unk10[2][1])(unk10, 0);
}

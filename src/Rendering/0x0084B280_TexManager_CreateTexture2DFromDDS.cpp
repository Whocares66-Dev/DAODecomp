// Candidate for 0x0084B280 TexManager::CreateTexture2DFromDDS. Check: python tools/daocheck.py <this file>
#include <string.h>
#include "Graphics/LockedRect.h"  // verified class header (tools/adopt.py)

namespace Graphics {

}

class Stub {
public:
	int GetDword_0xAC();
	unsigned int GetDword_0xA0();
};

class TexManager
{
public:
	struct DDSHeader
	{
		unsigned int magic;
		unsigned int size;
		unsigned int flags;
		unsigned int height;
		unsigned int width;
		unsigned int pitch;
		unsigned int depth;
		unsigned int mipCount;
	};

	struct DDSFormat
	{
		int id;
		int format;
		int unk08;
		unsigned int bpp;
		unsigned int dstBpp;
	};

	class TextureObject
	{
	public:
		virtual void unk00(); virtual void unk04(); virtual void unk08(); virtual void unk0C();
		virtual void unk10(); virtual void unk14(); virtual void unk18(); virtual void unk1C();
		virtual void unk20(); virtual void unk24(); virtual void unk28(); virtual void unk2C();
		virtual void unk30(); virtual void unk34(); virtual void unk38(); virtual void unk3C();
		virtual void unk40(); virtual void unk44(); virtual void unk48(); virtual void unk4C();
		virtual void unk50();
		virtual void LockRect(unsigned int level, void* rect, Graphics::LockedRect* locked, int flags);
		virtual void UnlockRect(unsigned int level);
	};

	class TexturePool
	{
	public:
		TextureObject* AcquireTexture(int width, int height, int mips, int format, int flags);
	};

	class TextureManager
	{
	public:
		static TextureManager* Get();
	};

	static void* CreateTexture2DFromDDS(const void* ddsHeader, const void* data, void* device, const void* formatInfo, int arg5);
};

struct Rect4
{
	int left;
	int top;
	unsigned int right;
	unsigned int bottom;
};

// FUNCTION: 0x0084B280
void* TexManager::CreateTexture2DFromDDS(const void* ddsHeader, const void* data, void* device, const void* formatInfo, int arg5)
{
	int maxSkip = ((Stub*)TextureManager::Get())->GetDword_0xAC();
	const DDSHeader* h = (const DDSHeader*)ddsHeader;
	const DDSFormat* fi = (const DDSFormat*)formatInfo;
	unsigned int width = h->width;
	unsigned int height = h->height;
	unsigned int mips = 1;
	if (h->flags & 0x20000) {
		mips = h->mipCount;
	}
	const char* src = (const char*)ddsHeader + 0x80;
	unsigned int count = fi->bpp * height * width;
	unsigned int skip = maxSkip - 1;
	if (mips > skip && skip > 0) {
		do {
			src += count;
			width = (width + 1) >> 1;
			height = (height + 1) >> 1;
			count = fi->bpp * height * width;
			mips--;
			skip--;
		} while (skip != 0);
	}
	if (width != 0 && height != 0) {
	Stub* mgr = (Stub*)TextureManager::Get();
	TextureObject* tex = ((TexturePool*)mgr->GetDword_0xA0())->AcquireTexture(width, height, mips, fi->format, arg5);
	if (tex != 0) {
	for (unsigned int level = 0; level < mips; level++) {
		Graphics::LockedRect lr;
		Rect4 rc;
		rc.top = 0;
		rc.left = 0;
		rc.bottom = height;
		rc.right = width;
		tex->LockRect(level, &rc, &lr, 0);
		char* dst = (char*)lr.bits;
		if (fi->id == 4) {
			int j = 0;
			for (unsigned int i = 0; i < count; i += fi->bpp) {
				memcpy(dst + j, src + i, 3);
				j += fi->dstBpp;
			}
		} else {
			memcpy(dst, src, count);
		}
		tex->UnlockRect(level);
		src += count;
		width = (width + 1) >> 1;
		height = (height + 1) >> 1;
		count = fi->bpp * height * width;
	}
	return tex;
	}
	}
	return 0;
}

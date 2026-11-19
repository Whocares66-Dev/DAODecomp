// Candidate for 0x0084B1D0 TexManager::CreateVolumeTextureFallback.

class VolTexture
{
public:
	int pad0[3];
	unsigned int width;
};

class TexDevice
{
public:
	virtual void unk00(); virtual void unk04(); virtual void unk08(); virtual void unk0C();
	virtual void unk10(); virtual void unk14(); virtual void unk18(); virtual void unk1C();
	virtual void unk20(); virtual void unk24(); virtual void unk28(); virtual void unk2C();
	virtual void unk30(); virtual void unk34(); virtual void unk38(); virtual void unk3C();
	virtual void unk40(); virtual void unk44(); virtual void unk48(); virtual void unk4C();
	virtual void unk50(); virtual void unk54(); virtual void unk58(); virtual void unk5C();
	virtual void unk60(); virtual void unk64(); virtual void unk68(); virtual void unk6C();
	virtual void unk70(); virtual void unk74(); virtual void unk78(); virtual void unk7C();
	virtual void unk80(); virtual void unk84(); virtual void unk88(); virtual void unk8C();
	virtual void unk90(); virtual void unk94(); virtual void unk98(); virtual void unk9C();
	virtual void unkA0(); virtual void unkA4();
	virtual VolTexture* unkA8();
	virtual void unkAC(); virtual void unkB0(); virtual void unkB4();
	virtual void unkB8(unsigned int w, unsigned int h, unsigned int d, int levels, int usage, int format, const void* header, const void* data);
};

class TexManager
{
public:
	struct VolHeader
	{
		int pad0[2];
		unsigned int flags;
		unsigned int d0C;
		unsigned int d10;
		int d14;
		unsigned int d18;
		int d1C;
	};

	struct VolFormatInfo
	{
		int pad0;
		int format;
	};

	static unsigned int LargestPowerOfTwoBelow(unsigned int n);
	static void CreateVolumeTextureFallback(const void* ddsHeader, const void* data, void* device, const void* formatInfo);
};

// FUNCTION: 0x0084B1D0
void TexManager::CreateVolumeTextureFallback(const void* ddsHeader, const void* data, void* device, const void* formatInfo)
{
	int levels = 1;
	const VolHeader* h = (const VolHeader*)ddsHeader;
	unsigned int uVar5 = h->d10;
	unsigned int uVar4 = h->d0C;
	unsigned int uVar6 = h->d18;
	if ((h->flags & 0x20000) != 0) {
		levels = h->d1C;
	}
	TexDevice* dev = (TexDevice*)device;
	VolTexture* tex = dev->unkA8();
	unsigned int uVar3 = tex->width;
	if ((uVar3 & (uVar3 - 1)) != 0) {
		uVar3 = LargestPowerOfTwoBelow(uVar3);
	}
	if (uVar5 >= uVar3) {
		uVar5 = uVar3;
	}
	if (uVar4 >= uVar3) {
		uVar4 = uVar3;
	}
	if (uVar6 >= uVar3) {
		uVar6 = uVar3;
	}
	if (levels != 1) {
		unsigned int mx = uVar4 > uVar6 ? uVar4 : uVar6;
		unsigned int m;
		if (uVar5 > (uVar4 > uVar6 ? uVar4 : uVar6)) {
			m = uVar5;
		} else {
			m = uVar4 > uVar6 ? uVar4 : uVar6;
		}
		for (; m > 0; m = m >> 1) {
		}
	}
	dev = (TexDevice*)device;
	dev->unkB8(uVar5, uVar4, uVar6, levels, 0, ((const VolFormatInfo*)formatInfo)->format, ddsHeader, data);
}

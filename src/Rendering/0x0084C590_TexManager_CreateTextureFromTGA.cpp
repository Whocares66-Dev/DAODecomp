// Candidate for 0x0084C590 TexManager::CreateTextureFromTGA. Check: python tools/daocheck.py <this file>

class TexManager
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
	virtual void unkA0(); virtual void unkA4(); virtual void unkA8();
	virtual void* CreateDeviceTexture(int w, int h, int levels, int usage, int format, int pool);

	struct TGAHeader
	{
		unsigned short pad0[6];
		unsigned short width;
		unsigned short height;
	};

	struct TGAFormatInfo
	{
		int pad0[2];
		int format;
	};

	class TGA
	{
	public:
		static TGAFormatInfo* GetFormatInfo(const void* tgaHeader);
	};

	class FillTGADataOp
	{
	public:
		void* texture;
		const void* header;
		const void* header2;
		TGAFormatInfo* info;
		virtual void Execute();
	};

	static void* CreateTextureFromTGA(const void* tgaHeader, void* device);
};

// FUNCTION: 0x0084C590
void* TexManager::CreateTextureFromTGA(const void* tgaHeader, void* device)
{
	TGAFormatInfo* info = TGA::GetFormatInfo(tgaHeader);
	if (info == 0) {
		return 0;
	}
	const TGAHeader* hdr = (const TGAHeader*)tgaHeader;
	TexManager* tm = (TexManager*)device;
	void* tex = tm->CreateDeviceTexture(hdr->width, hdr->height, 0, 4, info->format, 1);
	FillTGADataOp op;
	op.texture = tex;
	op.header = tgaHeader;
	op.header2 = tgaHeader;
	op.info = info;
	op.Execute();
	return tex;
}

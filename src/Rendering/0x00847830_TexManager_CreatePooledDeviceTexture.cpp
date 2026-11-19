// Candidate for 0x00847830 TexManager::CreatePooledDeviceTexture. Check: python tools/daocheck.py <this file>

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
};

// FUNCTION: 0x00847830
void* __stdcall CreatePooledDeviceTexture(const int* shape, void* renderer)
{
	void* pvVar1 = ((TexManager*)renderer)->CreateDeviceTexture(shape[0], shape[1], shape[2], 0, shape[3], shape[4]);
	if (pvVar1 == 0) {
		return 0;
	}
	*((unsigned char*)pvVar1 + 0x1c) = 1;
	return pvVar1;
}

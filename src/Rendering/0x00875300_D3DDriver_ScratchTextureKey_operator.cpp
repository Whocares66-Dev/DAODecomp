namespace D3DDriver {
class ScratchTextureKey {
public:
	int width;
	int height;
	int format;
	int operator<(const ScratchTextureKey& o) const;
};
}

using namespace D3DDriver;

// FUNCTION: 0x00875300
int ScratchTextureKey::operator<(const ScratchTextureKey& o) const
{
	return width < o.width
		|| (width == o.width && height < o.height)
		|| (width == o.width && height == o.height && format < o.format);
}

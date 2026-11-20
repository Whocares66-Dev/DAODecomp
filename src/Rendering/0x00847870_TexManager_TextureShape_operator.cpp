namespace TexManager {
class TextureShape {
public:
	int a;
	int b;
	int c;
	int d;
	int e;
	int operator<(const TextureShape& other) const;
};
}

using namespace TexManager;

// FUNCTION: 0x00847870
int TextureShape::operator<(const TextureShape& other) const
{
	if (a < other.a ||
		(a == other.a && b < other.b) ||
		(a == other.a && b == other.b && c < other.c) ||
		(a == other.a && b == other.b && c == other.c && d < other.d) ||
		(a == other.a && b == other.b && c == other.c && d == other.d && e < other.e))
		return true;
	return false;
}

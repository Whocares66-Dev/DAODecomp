// Candidate for 0x0096D640 FUN_0096D640. Check: python tools/daocheck.py <this file>

class GFxSprite
{
public:
	char *vfunction54();
};

class GFxSpriteOwner
{
public:
	void FUN_0096D640(char arg);
};

// FUNCTION: 0x0096D640
void GFxSpriteOwner::FUN_0096D640(char arg)
{
	GFxSprite *self = reinterpret_cast<GFxSprite *>(this);
	char *p = self->vfunction54();
	if (p != 0) {
		p[0x38] = arg;
	}
}

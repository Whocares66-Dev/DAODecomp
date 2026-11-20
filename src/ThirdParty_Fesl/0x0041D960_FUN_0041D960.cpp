// Candidate for 0x0041D960 FUN_0041D960. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

struct FeslKey_0041D960
{
	char pad0[4];
	signed char b4;
	signed char b5;
	short s6;
};

// FUNCTION: 0x0041D960
bool FUN_0041D960(const FeslKey_0041D960 *a, const FeslKey_0041D960 *b)
{
	if (a->s6 > b->s6)
		return true;
	if (a->s6 == b->s6)
	{
		if (a->b4 > b->b4)
			return true;
		if (a->b4 == b->b4 && a->b5 > b->b5)
			return true;
	}
	return false;
}

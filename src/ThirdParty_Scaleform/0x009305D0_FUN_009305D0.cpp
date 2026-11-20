// Candidate for 0x009305D0 FUN_009305D0. Check: python tools/daocheck.py <this file>

// Scaleform: copies a 4-byte value from an object (at +0x10 from the pointer stored at +8)
// into the target, and resets the target's state byte to 4, flushing it first when its state is 5 or more.

struct Target {
	unsigned char state;      // +0
	unsigned char pad1[3];
	int value;                // +4
	void FUN_00983360();      // flush, called when state >= 5
};

struct Source {
	char pad0[0x48];
	int value48;              // +0x48
};

struct Rec {
	char pad0[4];
	Target* target;           // +4
	char* base;               // +8, the object sits 0x10 bytes before it
};

// FUNCTION: 0x009305D0
void FUN_009305D0(Rec* rec)
{
	Source* s = rec->base ? (Source*)(rec->base - 0x10) : 0;
	Target* t = rec->target;
	int v = s->value48;
	if (t->state >= 5)
		t->FUN_00983360();
	t->value = v;
	t->state = 4;
}

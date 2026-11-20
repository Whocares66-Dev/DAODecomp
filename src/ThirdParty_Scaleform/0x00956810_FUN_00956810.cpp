// Scaleform: when the pointer at +8 is set, passes it to FUN_00956780 on the object at +4.

// Stand-in for the object at +4: the callee takes it in ecx (this) and one stack argument, ret 4.
struct GFxUnkTarget {
	void FUN_00956780(void* arg);
};

// Stand-in owner: +4 is the target, +8 the argument.
struct GFxUnkOwner {
	char pad0[4];
	GFxUnkTarget* unk4;
	void* unk8;

	void FUN_00956810();
};

// FUNCTION: 0x00956810
void GFxUnkOwner::FUN_00956810()
{
	if (unk8 != 0) {
		unk4->FUN_00956780(unk8);
	}
}

// Candidate for 0x00431F40 FUN_00431F40. Check: python tools/daocheck.py <this file>

namespace DirtySDK {
int __cdecl NetConnStatus(int selector, int value, void* buffer, int length);
int __cdecl NetConnShutdown(int flags);
}

struct FeslInner {
	char pad0[0x12c];
	unsigned char flags12c;
};

struct FeslOuter {
	int unk0;
	FeslInner* unk4;
};

// Shuts down the DirtySDK connection unless the flag at +0x12c of the inner object is set.
// FUNCTION: 0x00431F40
void __fastcall FUN_00431F40(FeslOuter* self)
{
	if ((self->unk4->flags12c & 1) == 0) {
		int status = DirtySDK::NetConnStatus(0x6f70656e, 0, 0, 0);
		if (status != 0) {
			DirtySDK::NetConnShutdown(0);
		}
	}
}

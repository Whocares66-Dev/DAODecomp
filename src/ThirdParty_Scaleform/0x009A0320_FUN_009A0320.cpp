// Candidate for 0x009A0320 FUN_009A0320. Check: python tools/daocheck.py <this file>

class GMemory {
public:
	static void __stdcall Free(void* ptr);
};

struct Holder {
	char pad0[0x10];
	void* ptr;
	void Release();
};

// FUNCTION: 0x009A0320
void Holder::Release() {
	GMemory::Free(ptr);
	ptr = 0;
}

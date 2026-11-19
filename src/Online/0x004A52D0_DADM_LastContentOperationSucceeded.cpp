// Candidate for 0x004A52D0 DADM::LastContentOperationSucceeded. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class DADM {
public:
	bool LastContentOperationSucceeded();
	int pad0[88];          // 0x000-0x15F
	unsigned char unk160;  // 0x160
	unsigned char unk161;  // 0x161
	unsigned char unk162;  // 0x162
};

// FUNCTION: 0x004A52D0
bool DADM::LastContentOperationSucceeded() {
	return unk162 == 0;
}

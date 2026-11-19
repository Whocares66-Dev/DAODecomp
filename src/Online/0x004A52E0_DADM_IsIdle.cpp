// Candidate for 0x004A52E0 DADM::IsIdle. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class DADM {
public:
	bool IsIdle();
	int pad0[8];          // 0x00-0x1F
	unsigned char unk20;  // 0x20
	unsigned char unk21;  // 0x21
};

// FUNCTION: 0x004A52E0
bool DADM::IsIdle() {
	return unk21 == 0;
}

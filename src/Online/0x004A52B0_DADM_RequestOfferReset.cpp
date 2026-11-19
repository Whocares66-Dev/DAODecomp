// Candidate for 0x004A52B0 DADM::RequestOfferReset. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class DADM {
public:
	void RequestOfferReset();
	int pad0[85];           // 0x000-0x153
	int unk154;             // 0x154
	unsigned char unk158;   // 0x158
	unsigned char unk159;   // 0x159
	unsigned char unk15A;   // 0x15A
	unsigned char unk15B;   // 0x15B
	unsigned char unk15C;   // 0x15C
	unsigned char unk15D;   // 0x15D
	unsigned char unk15E;   // 0x15E
	unsigned char unk15F;   // 0x15F
};

// FUNCTION: 0x004A52B0
void DADM::RequestOfferReset() {
	unk158 = 1;
	unk15F = 0;
}

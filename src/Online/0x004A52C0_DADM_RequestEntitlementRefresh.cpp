// Candidate for 0x004A52C0 DADM::RequestEntitlementRefresh. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class DADM {
public:
	void RequestEntitlementRefresh();
	int pad0[85];        // 0x000-0x153
	int unk154;          // 0x154
	unsigned char unk158; // 0x158
	unsigned char unk159; // 0x159
};

// FUNCTION: 0x004A52C0
void DADM::RequestEntitlementRefresh() {
	unk159 = 1;
}

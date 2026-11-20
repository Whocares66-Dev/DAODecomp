// Candidate for 0x009DB970 FUN_009DB970. Check: python tools/daocheck.py <this file>

// FUNCTION: 0x009DB970

class Mid {
public:
	char pad[0x28];
	int flag;
	void FUN_00946330(void* a, void* b);
};

class Outer {
public:
	char pad[0x10];
	char* p;
	Mid m;
	void FUN_009DB970();
};

void Outer::FUN_009DB970() {
	char* q = p;
	Mid* mid = &m;
	if (mid->flag != 0) {
		mid->FUN_00946330(q + 0x30, q + 0x3c);
	}
}

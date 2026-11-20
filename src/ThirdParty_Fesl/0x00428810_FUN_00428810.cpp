// Candidate for 0x00428810 FUN_00428810. Check: python tools/daocheck.py <this file>

struct FeslObj
{
	void FUN_0041fe20();
	void FUN_00424690(const char *name, const char *value);
	void FUN_00424580(const char *name, unsigned value);
	char _pad[0x20];
};

unsigned FUN_0041e160(unsigned value);
extern char *DAT_00bf1b08;

// FUNCTION: 0x00428810
void __stdcall FUN_00428810(FeslObj *param_1, const char *param_2, unsigned param_3)
{
	char *pcVar1 = DAT_00bf1b08;
	param_1->FUN_0041fe20();
	*(unsigned *)((char *)param_1 + 0x18) = 0x72616e6b;
	param_1->FUN_00424690("TXN", pcVar1);
	param_1->FUN_00424690("key", param_2);
	unsigned uVar2 = FUN_0041e160(param_3);
	param_1->FUN_00424580("periodId", uVar2);
}

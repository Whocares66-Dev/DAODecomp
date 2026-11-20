__forceinline int helper2(char b) { if (b == 3 || b == 4) return 1; return 0; }
__forceinline int helper(char a,char b) { if (a == 3 || a == 4) return helper2(b); return 0; }

// Compares two tags, treating 3 and 4 as equivalent.
// FUNCTION: 0x0092F9F0
char __fastcall FUN_0092F9F0(const char* self, void*, const char* other) { char a=*self; char b=*other; if (a != b) return helper(a,b); return true; }


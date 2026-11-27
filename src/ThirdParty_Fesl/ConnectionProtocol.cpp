extern void* DAT_00bf1178;
extern void* DAT_00bf1840;
extern const char* DAT_00bf1844;
extern int DAT_00bf1848;
extern void* DAT_00bf184c;
extern const char* DAT_00bf1850;
extern int DAT_00bf1854;
extern void* DAT_00bf1858;
extern const char* DAT_00bf185c;
extern int DAT_00bf1860;
extern void* DAT_00bf1864;
extern const char* DAT_00bf1868;
extern int DAT_00bf186c;
extern void* DAT_00bf1870;
extern const char* DAT_00bf1874;
extern int DAT_00bf1878;
extern void* DAT_00bf187c;
extern const char* DAT_00bf1880;
extern int DAT_00bf1884;
extern bool DAT_00c1d9f2;

// FUNCTION: 0x00422740
void FUN_00422740()
{
    if (!DAT_00c1d9f2) {
        DAT_00bf1840 = DAT_00bf1178;
        DAT_00bf1844 = "Hello";
        DAT_00bf1848 = 0;
        DAT_00bf184c = DAT_00bf1178;
        DAT_00bf1850 = "Ping";
        DAT_00bf1854 = 0;
        DAT_00bf1858 = DAT_00bf1178;
        DAT_00bf185c = "Goodbye";
        DAT_00bf1860 = 0;
        DAT_00bf1864 = DAT_00bf1178;
        DAT_00bf1868 = "Suicide";
        DAT_00bf186c = 0;
        DAT_00bf1870 = DAT_00bf1178;
        DAT_00bf1874 = "MemCheck";
        DAT_00bf1878 = 0;
        DAT_00bf187c = DAT_00bf1178;
        DAT_00bf1880 = "GetPingSites";
        DAT_00bf1884 = 0;
        DAT_00c1d9f2 = true;
    }
}

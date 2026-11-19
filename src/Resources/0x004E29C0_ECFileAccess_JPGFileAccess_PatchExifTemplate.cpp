// Candidate for 0x004E29C0 ECFileAccess::JPGFileAccess::PatchExifTemplate.

extern unsigned char DAT_00bf4a84;
extern unsigned char DAT_00bf4a85;
extern int DAT_00bf4a9a;
extern int DAT_00bf4aaa;
extern int DAT_00bf4ab8;
extern int DAT_00bf4abc;

namespace ECFileAccess {
class JPGFileAccess {
public:
    static void __stdcall PatchExifTemplate(int arg);
};
}

// FUNCTION: 0x004E29C0
void __stdcall ECFileAccess::JPGFileAccess::PatchExifTemplate(int arg)
{
    unsigned int v = (unsigned int)(arg + 0x60);
    DAT_00bf4a84 = (unsigned char)(v >> 8);
    DAT_00bf4a85 = (unsigned char)v;
    DAT_00bf4a9a = 0x14;
    DAT_00bf4aaa = 0x3a;
    DAT_00bf4ab8 = arg + 8;
    DAT_00bf4abc = 0x4c;
}

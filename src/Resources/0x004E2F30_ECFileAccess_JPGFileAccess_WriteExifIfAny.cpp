namespace ECFileAccess {
class JPGFileAccess {
public:
    static void __stdcall WriteExif(int arg);
    static void __stdcall WriteExifIfAny(int arg);
};
}

// FUNCTION: 0x004E2F30
void __stdcall ECFileAccess::JPGFileAccess::WriteExifIfAny(int arg)
{
    if (arg != 0) {
        WriteExif(arg);
    }
}

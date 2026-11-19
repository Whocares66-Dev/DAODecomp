namespace GUI {
class GUICommunityFeatures {
public:
    static wchar_t* __stdcall ScreenshotFolderOf(int type);
};
}

extern int DAT_00adef14;
extern int DAT_00adfaf4;
extern int DAT_00adfb4c;
extern int DAT_00adfba0;

// FUNCTION: 0x00620940
wchar_t* __stdcall GUI::GUICommunityFeatures::ScreenshotFolderOf(int type)
{
    switch (type) {
    case 0:
        return (wchar_t*)&DAT_00adfba0;
    case 1:
        return (wchar_t*)&DAT_00adfb4c;
    case 2:
        return (wchar_t*)&DAT_00adfaf4;
    default:
        return (wchar_t*)&DAT_00adef14;
    }
}

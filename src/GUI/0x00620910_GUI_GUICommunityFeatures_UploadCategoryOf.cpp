namespace GUI {
class GUICommunityFeatures {
public:
    static int __stdcall UploadCategoryOf(int type);
};
}

// FUNCTION: 0x00620910
int __stdcall GUI::GUICommunityFeatures::UploadCategoryOf(int type)
{
    if (type == 2) {
        return 5;
    }
    if (type == 1) {
        return 6;
    }
    return type == 0 ? 7 : 0;
}

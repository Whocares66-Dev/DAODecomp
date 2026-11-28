namespace std
{
struct wstring
{
    int pad[8];
    wstring();
    ~wstring()
    {
    }
};
} // namespace std

struct ScreenshotLocal
{
    std::wstring text;
    int unk20;
    int unk24;
    int unk28;
    unsigned char unk2C;
    ScreenshotLocal()
    {
        unk20 = 0;
        unk24 = 0;
        unk28 = 0;
        unk2C = 0;
    }
    ScreenshotLocal(const ScreenshotLocal &other)
    {
        unk20 = other.unk20;
        unk24 = other.unk24;
        unk28 = other.unk28;
        unk2C = other.unk2C;
    }
};

struct FileListBase
{
    FileListBase(ScreenshotLocal v);
};

class ScreenshotFileList
{
  public:
    void FUN_00408280(ScreenshotLocal v);
    void ScreenshotFileList_ctor();
};

// FUNCTION: 0x00624CD0
void ScreenshotFileList::ScreenshotFileList_ctor()
{
    FUN_00408280(ScreenshotLocal());
}

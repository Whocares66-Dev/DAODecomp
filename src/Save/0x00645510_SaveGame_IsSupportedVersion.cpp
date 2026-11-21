namespace Gff4 {
class TemplateView {
public:
    void* FindFieldById(unsigned int fieldId);
};

class StructReader {
public:
    int pad0;
    int pad1;
    int pad2;
    void* dataPtr;
    TemplateView* GetTemplateView(void* out);
    void GetStructField(void* out, void* field);
    int ReadDword(void* field, unsigned int* out);
    unsigned char ReadByte(void* field, unsigned char* defaultValue);
};

class ImageView {
public:
    void* data;
    unsigned int size;
    void* GetRootStructReader(void* out);
};
}

struct SaveScratch {
    int w0;
    int w1;
    int w2;
    int w3;
};

class SaveGame {
public:
    static bool __stdcall IsSupportedVersion(void* data, unsigned int size);
};

// FUNCTION: 0x00645510
bool __stdcall SaveGame::IsSupportedVersion(void* data, unsigned int size)
{
    static unsigned char s_acceptOldBuilds;
    Gff4::ImageView image;
    image.data = data;
    image.size = size;
    Gff4::StructReader root;
    Gff4::StructReader section;
    SaveScratch tv;
    int minVer = -1;
    bool result;

    image.GetRootStructReader(&root);
    if (root.dataPtr == 0) goto fail;
    {
        void* fld = root.GetTemplateView(&tv)->FindFieldById(0x3e84);
        root.GetStructField(&section, fld);
        if (section.dataPtr == 0) goto fail;
        {
            data = (void*)minVer;
            void* f1 = section.GetTemplateView(&tv)->FindFieldById(0x4182);
            minVer = section.ReadDword(f1, (unsigned int*)&data);
            data = (void*)0xffffffff;
            void* f2 = section.GetTemplateView(&tv)->FindFieldById(0x4183);
            int r2 = section.ReadDword(f2, (unsigned int*)&data);
            *(unsigned char*)&data = 0;
            void* f3 = section.GetTemplateView(&tv)->FindFieldById(0x3e87);
            section.ReadByte(f3, (unsigned char*)&data);
            if (r2 == -1) goto fail;
            goto success;
fail:
            result = false;
            goto tail;
success:
            result = r2 >= 0;
            goto tail;
        }
    }
tail:
    if (!s_acceptOldBuilds && minVer < 0x1ff7) {
        return false;
    }
    return result;
}

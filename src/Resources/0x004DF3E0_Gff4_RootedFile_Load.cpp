namespace Gff4 {
class Block;

class TemplateView {
public:
    int GetLabel();
    const void* image;
    unsigned int imageSize;
    const int* templateRecord;
    const void* fields;
};

class ImageView {
public:
    const void* data;
    unsigned int size;
    ImageView(const void* d, unsigned int s) : data(d), size(s) {}
    void* GetTemplateView(void* out, unsigned int index);
    __forceinline bool IsGff4() const
    {
        return data != 0 && size > 0x1c && *(const int*)data == 0x20464647 && ((const int*)data)[1] == 0x302e3456;
    }
};

struct TypeWord {
    unsigned int v;
    TypeWord(unsigned int word) : v(word) {}
    TypeWord(const TypeWord& o) : v(o.v) {}
};

class File {
public:
    int unk0[11];
    bool ReadTemplates(const void* data, unsigned int size);
    bool ReadBlockFromImage(const void* data, unsigned int size, unsigned int zero, TypeWord id, Block** out);
};

class RootedFile : public File {
public:
    bool Load(const void* volatile image, unsigned int size);
    void Reset();
    File* pendingTemplates;
    Block* rootBlock;
};
}

using namespace Gff4;

// FUNCTION: 0x004DF3E0
bool Gff4::RootedFile::Load(const void* volatile image, unsigned int size)
{
    const void* data = image;
    ImageView view(data, size);
    if (!view.IsGff4()) {
        return false;
    } else {
        Reset();
        bool ok = ReadTemplates(data, size);
        Block* out = 0;
        if (ok) {
            unsigned int hdr = ((const unsigned int*)view.data)[6];
            TemplateView tv;
            view.GetTemplateView(&tv, 0);
            unsigned int label = (unsigned int)tv.GetLabel();
            ok = ReadBlockFromImage((const char*)data + hdr, size - hdr, 0, TypeWord(label | 0x40000000), &out);
            if (ok) {
                rootBlock = out;
            }
        }
        return ok;
    }
    return false;
}

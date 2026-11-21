namespace std {
struct wstring {
    int proxy;
    union Buffer {
        wchar_t chars[8];
        wchar_t* ptr;
    } buffer;
    unsigned int size;
    unsigned int capacity;

    wstring();
    ~wstring();
};

template<class T>
struct vector {
    int pad[4];
    void push_back(const T& value);
};
}

namespace ECBase {
class ECString : public std::wstring {
public:
    bool EqualsNoCase(ECString* other);
};
}

namespace Gff4 {
class Field;
class TemplateRecord;

class TemplateView {
public:
    void* image;
    unsigned int imageSize;
    TemplateRecord* record;
    Field* fields;

    Field* FindFieldById(unsigned int fieldId);
};

class StructReader {
public:
    void* image;
    unsigned int imageSize;
    unsigned int typeIndex;
    void* dataPtr;

    TemplateView GetTemplateView();
    StructReader GetStructField(Field* field);
    std::wstring ReadWStringById(unsigned int fieldId, const std::wstring& defaultText);
};
}

class RIMTreeManager;

class RIMTree {
public:
    ECBase::ECString name;
    char pad1C[0x60];

    RIMTree(RIMTreeManager* manager);
    void ReadFromStruct(Gff4::StructReader* reader, RIMTree* parent, const std::wstring* name);
};

namespace Messages {
class Observable {
public:
    virtual ~Observable();
    void* observers;
};
}

class RIMTreeManager : public Messages::Observable {
public:
    RIMTree* rootTree;
    std::vector<RIMTree*> loadedTrees;
    std::vector<RIMTree*> loadingTrees;
    std::vector<RIMTree*> queuedTrees;
    std::vector<RIMTree*> unloadingTrees;
    float unloadTimer;
    std::vector<RIMTree*> childTrees;

    void Clear();
    bool ReadTree(Gff4::StructReader* reader, const std::wstring* parentName);

private:
    __forceinline void RegisterTree(RIMTree* tree, const std::wstring* parentName) {
        if (!parentName)
            rootTree = tree;
        else
            childTrees.push_back(tree);
    }
};

// FUNCTION: 0x00A59CB0
bool RIMTreeManager::ReadTree(Gff4::StructReader* reader, const std::wstring* parentName)
{
    bool result = true;
    Gff4::StructReader field = reader->GetStructField(reader->GetTemplateView().FindFieldById(0xcda));
    if (!field.dataPtr)
        return false;

    if (rootTree && !parentName) {
        std::wstring name = field.ReadWStringById(0xcdd, std::wstring());
        RIMTree* loaded = rootTree;
        ECBase::ECString* loadedName = &loaded->name;
        if (reinterpret_cast<ECBase::ECString*>(&name)->EqualsNoCase(loadedName) == true)
            result = false;
    }

    if (result == true) {
        if (rootTree && !parentName)
            Clear();

        RIMTree* tree = new RIMTree(this);
        RegisterTree(tree, parentName);
        tree->ReadFromStruct(&field, 0, parentName);
    }
    return result;
}

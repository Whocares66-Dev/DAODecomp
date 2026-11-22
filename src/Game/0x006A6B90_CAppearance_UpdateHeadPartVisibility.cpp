namespace std {
class wstring {
public:
    wchar_t buf[8];
    int unk10;
    int size;
    int res;
    wstring();
    ~wstring();
};
}

namespace ECBase {
class ECString {
public:
    std::wstring Left(int count);
    std::wstring FUN_004C3510(int i);
};
}

namespace Graphics {
class IRenderableNode {
public:
    char pad0[0x24];
    unsigned int flags;
    void SyncUmbraProperties(unsigned int oldFlags);
    __forceinline void SetHidden(bool hidden) {
        unsigned int oldFlags = flags;
        if (hidden) flags |= 0x400;
        else flags &= ~0x400;
        if (flags != oldFlags) SyncUmbraProperties(oldFlags);
    }
};
}

class ModelNode {
public:
    virtual void vf00();  virtual void vf04();  virtual void vf08();  virtual void vf0C();
    virtual void vf10();  virtual void vf14();  virtual void vf18();  virtual void vf1C();
    virtual void vf20();  virtual void vf24();  virtual void vf28();  virtual void vf2C();
    virtual void vf30();  virtual void vf34();  virtual void vf38();  virtual void vf3C();
    virtual void vf40();  virtual void vf44();  virtual void vf48();  virtual void vf4C();
    virtual void vf50();  virtual void vf54();  virtual void vf58();  virtual void vf5C();
    virtual void vf60();  virtual void vf64();  virtual void vf68();  virtual void vf6C();
    virtual Graphics::IRenderableNode* FindNode(const std::wstring* name);
};

struct Holder {
    int unk0;
    ModelNode* model;
};

struct ModelRef {
    int pad0[6];
    Holder* holder;
};

class CAppearance {
public:
    char pad0[0x5D];
    unsigned char decapitated;
    bool HeadPartName(std::wstring* out, unsigned char part);
    static void __cdecl UpdateHeadPartVisibility(void* appearance, void* model);
};

Graphics::IRenderableNode* FindEquipmentPartNode(CAppearance* app, ModelRef* obj, unsigned char part);

// FUNCTION: 0x006A6B90
void __cdecl CAppearance::UpdateHeadPartVisibility(void* appearance, void* model)
{
    if (appearance != 0 && model != 0) {
        ModelNode* holderModel = ((ModelRef*)model)->holder->model;
        if (holderModel != 0) {
            unsigned char decap = ((CAppearance*)appearance)->decapitated;
            unsigned char part = 0;
            for (; part < 6; ++part) {
                std::wstring name;
                ((CAppearance*)appearance)->HeadPartName(&name, part);
                if (name.size == 0) continue;
                {
                    int i;
                    for (i = 1; i < 10; ++i) {
                        std::wstring key = ((ECBase::ECString*)&((ECBase::ECString*)&name)->Left(name.size - 1))->FUN_004C3510(i);
                        Graphics::IRenderableNode* node = holderModel->FindNode(&key);
                        if (node == 0) {
                            break;
                        }
                        if (decap == 1) {
                            if (part == 4) node->SetHidden(false);
                            else node->SetHidden(true);
                        } else {
                            if (part == 4) node->SetHidden(true);
                            else node->SetHidden(false);
                        }
                    }
                }
            }

            Graphics::IRenderableNode* n = FindEquipmentPartNode((CAppearance*)appearance, (ModelRef*)model, 5);
            if (n != 0) {
                if (decap == 1) n->SetHidden(true);
                else n->SetHidden(false);
            }
        }
    }
}


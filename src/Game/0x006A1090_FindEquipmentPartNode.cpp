#include <windows.h>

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
    bool operator==(const unsigned short* text);
};
}

class CAppearance {
public:
    void EquipmentPartName(std::wstring* out, unsigned char part);
};

class ModelNode {
public:
    virtual void vf00();  virtual void vf04();  virtual void vf08();  virtual void vf0C();
    virtual void vf10();  virtual void vf14();  virtual void vf18();  virtual void vf1C();
    virtual void vf20();  virtual void vf24();  virtual void vf28();  virtual void vf2C();
    virtual void vf30();  virtual void vf34();  virtual void vf38();  virtual void vf3C();
    virtual void vf40();  virtual void vf44();  virtual void vf48();  virtual void vf4C();
    virtual void vf50();  virtual void vf54();  virtual void vf58();  virtual void vf5C();
    virtual void vf60();  virtual void vf64();  virtual void vf68();  virtual void vf6C();
    virtual ModelNode* FindNode(const std::wstring* name);
};

struct Holder {
    int unk0;
    ModelNode* model;        // +0x04
};

struct ModelRef {
    int pad0[6];
    Holder* holder;          // +0x18
};

// FUNCTION: 0x006A1090
ModelNode* FindEquipmentPartNode(CAppearance* app, ModelRef* obj, unsigned char part)
{
    struct ChestName { int pad[7]; };
    static ChestName s_chestNodeNames[3];
    std::wstring name;
    ModelNode* node = 0;
    if (obj != 0 && obj->holder->model != 0) {
        app->EquipmentPartName(&name, part);
        if (name.size != 0) {
            if (((ECBase::ECString*)&name)->operator==((const unsigned short*)L"<chest>")) {
                std::wstring* p = (std::wstring*)s_chestNodeNames;
                unsigned i = 0;
                do {
                    node = obj->holder->model->FindNode(p);
                    if (node != 0) break;
                    i += 0x1c;
                    p += 1;
                } while (i < 0x54);
            } else {
                node = obj->holder->model->FindNode(&name);
            }
        }
    }
    return node;
}

namespace ECBase {
template <class T>
class ECDynArray {
public:
    void RemoveAt(unsigned int index);
};
}

class Stub {
public:
    virtual void unk0();
    virtual void unk1();
    virtual void unk2();
    virtual void unk3();
    virtual void unk4();
    virtual void unk5();
    virtual void unk6();
    virtual void unk7();
    virtual void unk8();
    virtual void unk9();
    ECBase::ECDynArray<unsigned int>* GetAddress_0xC();
};

class ContentManager {
public:
    int pad0[0xa4 / 4];
    Stub field_0xA4;
    int FindDownloadingContent(void* contentId);
    void MarkProgressDirty();
    void RemoveDownloadingContent(void* contentId);
};

// FUNCTION: 0x004AB7C0
void ContentManager::RemoveDownloadingContent(void* contentId)
{
    int index = FindDownloadingContent(contentId);
    if (index != -1) {
        field_0xA4.GetAddress_0xC()->RemoveAt(index);
    }
    field_0xA4.unk9();
    MarkProgressDirty();
}

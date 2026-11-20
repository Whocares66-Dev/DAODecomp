class GFxResourceData {
public:
    class DataInterface {
    public:
        virtual ~DataInterface();
        virtual void FUN_009CED30(void* key);
    };
};
class GFxImageFileResourceCreator : public GFxResourceData::DataInterface {};
struct GFxResourceDataValue {
    GFxResourceData::DataInterface* interfacePtr;
    void* key;
};
__forceinline GFxImageFileResourceCreator* GetCreator() {
    static GFxImageFileResourceCreator DAT_00C3FAF0;
    return &DAT_00C3FAF0;
}
// Initializes resource data with the shared image file creator and its key.
// FUNCTION: 0x0091E460
void FUN_0091E460(GFxResourceDataValue* out, void* key) {
    GFxImageFileResourceCreator* creator = GetCreator();
    ((GFxResourceData::DataInterface*)(void*)creator)->FUN_009CED30(key);
    out->key = key;
    out->interfacePtr = creator;
}

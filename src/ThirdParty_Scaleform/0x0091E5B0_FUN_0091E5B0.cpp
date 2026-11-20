class GFxResourceData {
public:
    class DataInterface {
    public:
        virtual ~DataInterface();
        virtual void FUN_009CED30(void* key);
    };
};
class GFxImageResourceCreator : public GFxResourceData::DataInterface {
public:
    virtual ~GFxImageResourceCreator();
};
struct ResourceData { GFxResourceData::DataInterface* iface; void* data; };
__forceinline GFxImageResourceCreator& GetImageCreator() { static GFxImageResourceCreator creator; return creator; }
// Creates resource data using the shared image resource creator.
// FUNCTION: 0x0091E5B0
ResourceData* FUN_0091E5B0(ResourceData* out, void* data) {
    GFxImageResourceCreator& creator = GetImageCreator();
    if (data) {
        ((GFxResourceData::DataInterface&)creator).FUN_009CED30(data);
        out->data = data;
        out->iface = &creator;
    } else {
        out->iface = 0;
        out->data = 0;
    }
    return out;
}


struct ChangeHandlerData {
    void FUN_009E0030(int value, int event);
};
struct GFxGlyphRasterCache {
    struct TextureEventHandler {
        int unk0;
        ChangeHandlerData* ChangeHandler_data;
        int unk8;
        void vfunction2(int unused, int event);
    };
};
// FUNCTION: 0x009E0190
void GFxGlyphRasterCache::TextureEventHandler::vfunction2(int, int event)
{
    if (event == 1)
        ChangeHandler_data->FUN_009E0030(unk8, 0);
    if (event == 2)
        ChangeHandler_data->FUN_009E0030(unk8, 1);
}

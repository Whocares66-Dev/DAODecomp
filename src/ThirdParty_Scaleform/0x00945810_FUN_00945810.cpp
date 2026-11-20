struct FUN_00945810_Data {
    int pad0[0x2c / 4];
    int width;
    int height;
    int pad34[0x6c / 4 - 0x34 / 4];
    float scale;
    unsigned char flags;
};

struct FUN_00945810_Object {
    FUN_00945810_Data* data;
    void GetSize(float* width, float* height);
};

// FUNCTION: 0x00945810
void FUN_00945810_Object::GetSize(float* width, float* height) {
    *width = (float)data->width;
    *height = (float)data->height;
    if (data->flags & 0x80) {
        *width = *width * data->scale;
        *height = data->scale * *height;
    }
}

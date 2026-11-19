namespace GUI {
struct ImageCreateInfo;
class ScaleformManager {
public:
    void* CreateAtlasImage(ImageCreateInfo& createInfo);
};
}

struct GUI::ImageCreateInfo {
    int type;
};

class GFxImageCreator {
public:
    void* CreateImage(GUI::ImageCreateInfo& createInfo);
};

class EclipseGFxImageCreator : public GFxImageCreator {
public:
    void* CreateImage(GUI::ImageCreateInfo& createInfo);
};

extern GUI::ScaleformManager* g_scaleformManager;

// FUNCTION: 0x00512310
void* EclipseGFxImageCreator::CreateImage(GUI::ImageCreateInfo& createInfo)
{
    switch (createInfo.type) {
    case 2:
        return g_scaleformManager->CreateAtlasImage(createInfo);
    default:
        return GFxImageCreator::CreateImage(createInfo);
    }
}

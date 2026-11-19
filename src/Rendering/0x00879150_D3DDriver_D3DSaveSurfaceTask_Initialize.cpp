namespace ECBase {
class ECString {
public:
    int pad0[7];
    void Assign(const wchar_t* s);
};
}

namespace D3DDriver {
class D3DSaveSurfaceTask {
public:
    int pad0[6];
    int imageFormat;
    ECBase::ECString fileName;
    int surface;
    int texture;
    void Initialize(const wchar_t* fileName, int imageFormat, int texture);
};
}

// FUNCTION: 0x00879150
void D3DDriver::D3DSaveSurfaceTask::Initialize(const wchar_t* fileName, int imageFormat, int texture)
{
    this->imageFormat = imageFormat;
    this->fileName.Assign(fileName);
    this->surface = 0;
    this->texture = texture;
}

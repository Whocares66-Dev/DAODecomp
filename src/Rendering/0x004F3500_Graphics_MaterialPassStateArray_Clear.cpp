namespace Graphics {
class PassBinding {
public:
    ~PassBinding();
    int pad0[3];
};

class MaterialPassStateArray {
public:
    PassBinding* data;
    unsigned int count;
    void Clear();
};
}

// FUNCTION: 0x004F3500
void Graphics::MaterialPassStateArray::Clear()
{
    if (this->data) {
        delete[] this->data;
    }
    this->data = 0;
    this->count = 0;
}

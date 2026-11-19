namespace Graphics {
class PassBinding {
public:
    PassBinding();
    ~PassBinding();
    int pad0[3];
};

class MaterialPassStateArray {
public:
    MaterialPassStateArray(unsigned int count);
    PassBinding* data;
    unsigned int count;
    void Clear();
};
}

// FUNCTION: 0x004F4C20
Graphics::MaterialPassStateArray::MaterialPassStateArray(unsigned int count)
{
    this->data = 0;
    this->count = count;
    if (count > 0) {
        this->data = new Graphics::PassBinding[count];
    }
}

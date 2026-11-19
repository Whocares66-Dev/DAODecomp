namespace Graphics {

class ResourceHandle {
public:
    int unk0;
    int unk4;
    ResourceHandle& operator=(const ResourceHandle& other);
};

class PassBinding {
public:
    PassBinding();
    ~PassBinding();
    int pass;
    ResourceHandle states;
};

class MaterialPassStateArray {
public:
    PassBinding* data;
    unsigned int count;
    void Clear();
    void Resize(unsigned int count);
};
}

// FUNCTION: 0x004F4F70
void Graphics::MaterialPassStateArray::Resize(unsigned int count)
{
    Graphics::PassBinding* ptr = 0;
    if (count > 0) {
        ptr = new Graphics::PassBinding[count];
        unsigned int n = this->count;
        if (count < n) {
            n = count;
        }
        for (unsigned int i = 0; i < n; ++i) {
            Graphics::PassBinding* src = this->data;
            Graphics::PassBinding* s = &src[i];
            ptr[i].pass = s->pass;
            ptr[i].states = s->states;
        }
        if (this->data) {
            delete[] this->data;
        }
        this->count = count;
        this->data = ptr;
    } else {
        this->Clear();
    }
}

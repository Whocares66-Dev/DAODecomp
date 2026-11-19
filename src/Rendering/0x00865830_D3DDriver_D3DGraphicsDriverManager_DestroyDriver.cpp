namespace D3DDriver {

class D3DGraphicsDriver {
public:
    virtual ~D3DGraphicsDriver();
};

class D3DGraphicsDriverManager {
public:
    void DestroyDriver();
    int pad0[15];              // +0x00..+0x38
    D3DGraphicsDriver* driver; // +0x3C
};

// FUNCTION: 0x00865830
void D3DGraphicsDriverManager::DestroyDriver()
{
    delete driver;
    driver = 0;
}

}

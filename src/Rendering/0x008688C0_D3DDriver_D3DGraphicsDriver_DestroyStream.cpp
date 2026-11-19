namespace D3DDriver {
class D3DStream {
public:
    virtual void Destroy(int freeMemory);
    virtual unsigned char GetFlags();
};

class D3DGraphicsDriver {
public:
    void DestroyStream(D3DStream* stream);
};
}

// FUNCTION: 0x008688C0
void D3DDriver::D3DGraphicsDriver::DestroyStream(D3DStream* stream)
{
    if (stream->GetFlags() & 2)
        stream->Destroy(1);
    else
        stream->Destroy(1);
}

namespace ECResMan
{

class Cipher
{
  public:
    virtual int vf00(void *p, unsigned int n, unsigned char *out) = 0;
    virtual void vf04() = 0;
    virtual void vf08() = 0;
    virtual void vf0C() = 0;
    virtual void vf10() = 0;
    virtual void vf14() = 0;
    virtual int vf18(void *bytes, unsigned int size, unsigned int *count, unsigned char *out) = 0;
};

class ErfSource
{
  public:
    bool Decrypt(void *bytes, unsigned int size);
    char pad0[0xa8];
    Cipher *cipher;
    int unkAC;
    int key[2];
};

} // namespace ECResMan

// FUNCTION: 0x004D0790
bool ECResMan::ErfSource::Decrypt(void *bytes, unsigned int size)
{
    if (cipher != 0)
    {
        unsigned char flag;
        unsigned int count;
        if (!cipher->vf00(key, 8, &flag))
            return false;
        count = 0;
        cipher->vf18(bytes, size, &count, &flag);
        if (count != size)
            return false;
    }
    return true;
}

namespace NXU
{
class CustomCopy
{
  public:
    void *FUN_008BC8C0(void *);
    void customCopyFrom(void *dest, void *src);
};
} // namespace NXU

// FUNCTION: 0x008BD160
void NXU::CustomCopy::customCopyFrom(void *dest, void *src)
{
    void *value = FUN_008BC8C0(*(void **)((char *)src + 0x6c));
    *(void **)((char *)dest + 0x70) = value;
}

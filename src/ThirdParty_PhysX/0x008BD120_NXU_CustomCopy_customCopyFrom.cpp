namespace NXU
{
class CustomCopy
{
  public:
    void *FUN_008BC7E0(void *value);
    void customCopyFrom(void *dest, void *src);
};
} // namespace NXU

// FUNCTION: 0x008BD120
void NXU::CustomCopy::customCopyFrom(void *dest, void *src)
{
    *(void **)((char *)dest + 0x70) = FUN_008BC7E0(*(void **)((char *)src + 0x6c));
}

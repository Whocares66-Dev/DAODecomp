namespace NXU
{
class CustomCopy
{
  public:
    void *FUN_008BC700(unsigned int value);
    void customCopyFrom(void *dest, void *src);
};
} // namespace NXU

// FUNCTION: 0x008BD0E0
void NXU::CustomCopy::customCopyFrom(void *dest, void *src)
{
    *(void **)((char *)dest + 0x70) = FUN_008BC700(*(unsigned int *)((char *)src + 0x6c));
}

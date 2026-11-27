namespace NXU {
struct CustomCopy {
  void *FUN_008BC750(void *value);
  void customCopyTo(void *dest, void *src);
};
} // namespace NXU

// FUNCTION: 0x008BD140
void NXU::CustomCopy::customCopyTo(void *dest, void *src) {
  *(void **)((char *)dest + 0x6c) =
      FUN_008BC750(*(void **)((char *)src + 0x70));
}

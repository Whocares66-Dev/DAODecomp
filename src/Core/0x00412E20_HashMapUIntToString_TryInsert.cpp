namespace std {
struct wstring {
  int pad[7];
  wstring(const wchar_t *s);
  wstring(const wstring &other);
  ~wstring();
};
} // namespace std

class HashMapUIntToString {
public:
  unsigned char TryInsert(unsigned int *key, const std::wstring &text);
  char *FUN_0040D830(int *out, unsigned int *key);
};

// FUNCTION: 0x00412E20
unsigned char HashMapUIntToString::TryInsert(unsigned int *key,
                                             const std::wstring &text) {
  int local38[4];
  local38[3] = *key;
  std::wstring local28(text);
  char *r = FUN_0040D830(local38, (unsigned int *)&local38[3]);
  unsigned char uVar1 = *(unsigned char *)(r + 8);
  return uVar1;
}

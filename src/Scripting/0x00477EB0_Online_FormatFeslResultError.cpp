// Candidate for 0x00477EB0 Online::FormatFeslResultError.

namespace std {
struct wstring {
  int pad[7];
  wstring();
  ~wstring();
};
} // namespace std

class FeslResult {
public:
  bool FUN_0041FCE0();
  unsigned int GetDword_0x20();
};

class OnlineFeatures {
public:
  void GetFeslErrorText(std::wstring *out, unsigned int code, int count,
                        void *entries);
};

namespace Online {
class FormatHelper {
public:
  void FormatFeslResultError(FeslResult *result, int unused);
};
} // namespace Online

// FUNCTION: 0x00477EB0
void Online::FormatHelper::FormatFeslResultError(FeslResult *result,
                                                 int unused) {
  OnlineFeatures *self = (OnlineFeatures *)this;
  if (result->FUN_0041FCE0()) {
    void *entries = 0;
    int count = 0;
    char buf[28];
    self->GetFeslErrorText((std::wstring *)buf, result->GetDword_0x20(), count,
                           entries);
    ((std::wstring *)buf)->~wstring();
  }
}

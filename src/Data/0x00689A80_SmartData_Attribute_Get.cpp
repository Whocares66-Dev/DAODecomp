// Candidate for 0x00689A80 SmartData::Attribute::Get. Check: python
// tools/daocheck.py <this file> Put the declarations it needs above (classes,
// callees, globals), then the function.

namespace SmartData {
class Attribute {
public:
  virtual unsigned int Get();
};
} // namespace SmartData

class CCArea {
public:
  int pad0[50];
};

class SharedCharacterStage : public CCArea, public SmartData::Attribute {
public:
  SharedCharacterStage();
  virtual unsigned int Get();
};

SharedCharacterStage::SharedCharacterStage() {}

// FUNCTION: 0x00689A80
unsigned int SmartData::Attribute::Get() {
  return reinterpret_cast<SharedCharacterStage *>(
             reinterpret_cast<char *>(this) - 200)
      ->SharedCharacterStage::Get();
}

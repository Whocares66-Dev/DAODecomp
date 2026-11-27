#pragma once

#include <string.h>
#include <stddef.h>
namespace Gff4 {
class Template;
}

#include "VC8StringOperations.h"
#include <vector>

namespace ECBase {
class ECString;
}

class CreatureProperty {
public:
  virtual void vf00() = 0;
  virtual ~CreatureProperty();
  virtual void *Clone(void *) = 0;
  virtual float GetTotal() = 0;
  virtual void SetBase(float);
  virtual float GetBase();
  virtual float GetModifier();
  virtual void AddModifier(float);
  virtual void SetModifier(float);
  virtual float GetCurrent();
  virtual void AddCurrent(float);
  virtual void SetCurrent(float);
  virtual void SetMinimumCurrent(float);
  virtual void Regenerate(int);
  virtual void SetRegenerationParameter(int, int);
  virtual int GetSaveStructType() = 0;
  virtual bool IsModified();
  virtual void WriteToSave(void *);
  virtual void ReadFromSave(void *);
  virtual void ClearModified();
  static CreatureProperty *Create(ECBase::ECString *, std::wstring *,
                                  std::vector<CreatureProperty *> *, void *,
                                  int);
  CreatureProperty(void *source);
  // inline in the constructors of the subclasses (CreaturePropertySimple
  // 0x0079C660): the limits and the name zeroed
  __forceinline CreatureProperty() {
    minimum = 0.0f;
    minimumAsCleared = 0.0f;
    maximum = 0.0f;
    maximumAsCleared = 0.0f;
    memset(name, 0, 20);
  }
  void SetLimits(float maximum, float minimum);
  void SetLimitsFromRow(void *table, unsigned int row);
  static void DefineSaveStruct(Gff4::Template *templ);
  wchar_t
      name[20]; // +0x4 own, 6 files; also: Name name (base-of-matched, 1 files)
  float minimum; // +0x2C own, 13 files; also: ? minimum (base-of-matched, 4
                 // files)
  float
      minimumAsCleared; // +0x30 own, 11 files; also: int unk30 (own, 2 files),
                        // ? minimumAsCleared (base-of-matched, 4 files)
  float maximum; // +0x34 own, 13 files; also: ? maximum (base-of-matched, 4
                 // files)
  float maximumAsCleared; // +0x38 own, 11 files; also: float minimum,
                          // minimumAsCleared, maximum, maximumAsCleared
                          // (base-of-matched, 4 files)
};

typedef char
    CreatureProperty_name_at_0x4[offsetof(CreatureProperty, name) == 0x4 ? 1
                                                                         : -1];
typedef char CreatureProperty_minimum_at_0x2C
    [offsetof(CreatureProperty, minimum) == 0x2C ? 1 : -1];
typedef char CreatureProperty_maximumAsCleared_at_0x38
    [offsetof(CreatureProperty, maximumAsCleared) == 0x38 ? 1 : -1];
typedef char
    CreatureProperty_size_is_0x3C[sizeof(CreatureProperty) == 0x3C ? 1 : -1];

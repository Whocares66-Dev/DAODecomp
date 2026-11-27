#pragma once
#include <string>
#include <vector>
#include "CreatureProperty.h"
#include "DerivedFunctionality.h"

class CreaturePropertyDerived : public CreatureProperty,
                                public DerivedFunctionality {
public:
  virtual void vf00();                  /* override slot 0, not yet matched */
  virtual ~CreaturePropertyDerived() {} // slot 1, 0x00795B70
  virtual void *Clone(void *stats);     // override slot 2, matched, 0x0079C910
  virtual float GetTotal();             // override slot 3, matched, 0x0079C970
  virtual int
  GetSaveStructType(); /* override slot 15, not yet matched, named after
                          CreaturePropertyAttribute::GetSaveStructType */
  CreaturePropertyDerived(void *container, int engineLink);
  __forceinline CreaturePropertyDerived(CreaturePropertyDerived *source,
                                        void *stats) throw()
      : CreatureProperty(source),
        DerivedFunctionality(source ? (char *)source + 0x3c : 0, stats) {}
};

#include "Offer.h"
#include "ECBase/ECString.h"
#include <string>
#include <windows.h>

// FUNCTION: 0x00498C10
Offer::Offer(const ECBase::ECString &p1, const ECBase::ECString &p2, const ECBase::ECString &p3, ECBase::ECString *p4,
             const ECBase::ECString &p5, const ECBase::ECString &p6, const ECBase::ECString &p7,
             const ECBase::ECString &p8, const ECBase::ECString &p9, const ECBase::ECString &p10,
             const ECBase::ECString &p11, const ECBase::ECString &p12, const ECBase::ECString &p13,
             const ECBase::ECString &p14, unsigned char p15, unsigned char p16, unsigned char p17)
    : contentId(p1), version(p2), downloadUrl(p3), key(p5), image(p6), title(p7), rating(p8), publisher(p9),
      releaseDate(p10), description(p11), grantDate(p12), size(p13), gameVersion(p14)
{
    isBioWare = p15;
    emailUsedForRequest = p16;
    flag172 = p17;
    isOlderThanADay = 0;
    moduleId = p4->WideToLong();
    MarkStaleIfOlderThanADay();
}

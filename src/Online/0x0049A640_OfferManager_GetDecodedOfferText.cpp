#include <intrin.h>
#include "OfferManager.h"
#include "Offer.h"
#include "EclipseGame.h"
#include "OnlineFeatures.h"
#include "MD5.h"
#include "ECBase/ECString.h"

// out of line in the exe (0x004C3F90)
template<> void ECBase::PoolString::resize(ECBase::PoolString::size_type);

// the character's address, clamped to the terminator past the end (std::wstring's checked element access)
static __forceinline wchar_t* ClampedCharAt(ECBase::ECString* s, unsigned int i)
{
    if (i <= s->size()) {
        return const_cast<wchar_t*>(s->c_str()) + i;
    }
    _ReadWriteBarrier();
    unsigned int n = s->size();
    return const_cast<wchar_t*>(s->c_str()) + n;
}

// 0x004988B0, from src/Online/OfferManager.cpp: its body has to be visible here (same original unit)
void OfferManager::DecodeObfuscatedString(ECBase::ECString* key, ECBase::ECString* s)
{
    if (!s->empty()) {
        if (!key->empty()) {
            unsigned char digest[16]; memset(digest, 0, sizeof(digest));
            MD5 md5;
            md5.HashString((WString*)key, digest);
            int k = 0;
            for (unsigned i = 0; i < (unsigned)s->size(); i += 2) {
                if (k == 0x10) {
                    k = 0;
                }
                unsigned char b = (unsigned char)(L"0x" + s->CheckedSubstring(i, 2)).WideToLong();
                b ^= digest[k];
                *ClampedCharAt(s, i >> 1) = (wchar_t)(b + 0x30);
                k++;
            }
            s->resize((unsigned)s->size() >> 1);
        }
    }
}

// FUNCTION: 0x0049A640
void OfferManager::GetDecodedOfferText(const Offer* offer, ECBase::ECString& outText)
{
    outText = offer->unk58;
    if (!outText.empty() && EclipseGame::Get() != 0) {
        OnlineFeatures* features = EclipseGame::Get()->GetOnlineFeatures();
        ECBase::ECString key;
        if (offer->unk171) {
            key = features->strA;
            if (key.empty()) {
                key = features->strB;
            }
        } else {
            key = features->accountName2;
        }
        DecodeObfuscatedString(&key, &outText);
    }
}

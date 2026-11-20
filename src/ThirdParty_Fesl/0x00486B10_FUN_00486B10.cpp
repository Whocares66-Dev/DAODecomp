namespace std { class wstring { public: int pad[7]; ~wstring(); }; }
namespace ECFileAccess { class ImageTextInfo { public: int pad[7]; ~ImageTextInfo(); }; }
namespace Fesl {
class FeslDate { public: virtual ~FeslDate() {} int pad4[2]; };
class FeslDateTime : public FeslDate { public: ~FeslDateTime() {} };
}
namespace Online {
class __declspec(novtable) DatedRecord : public Fesl::FeslDateTime {
public:
 std::wstring first;
 std::wstring second;
 int pad44[3];
 ECFileAccess::ImageTextInfo image;
 ~DatedRecord();
};
// Destroys the record's image and strings, then its date base.
// FUNCTION: 0x00486B10
DatedRecord::~DatedRecord() {}
}

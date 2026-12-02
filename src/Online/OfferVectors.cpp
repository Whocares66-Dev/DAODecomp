#include "AddInItem.h"
#include "LockerUploadRequest.h"
#include "Offer.h"
#include "OfferTag.h"
#include <vector>

// The vector members OfferManager.cpp and LockerManager.cpp call out of line (declared there without a body).

// FUNCTION: 0x0049B9F0 std::vector<OfferTag>::_Tidy
template __declspec(noinline) void std::vector<OfferTag>::_Tidy();

// FUNCTION: 0x0049D1E0 std::vector<Offer>::push_back
template __declspec(noinline) void std::vector<Offer>::push_back(const Offer &);

// FUNCTION: 0x0049D290 std::vector<OfferTag>::push_back
template __declspec(noinline) void std::vector<OfferTag>::push_back(const OfferTag &);

// FUNCTION: 0x004A28B0 std::vector<AddInItem>::push_back
template __declspec(noinline) void std::vector<AddInItem>::push_back(const AddInItem &);

// FUNCTION: 0x00493F20 std::vector<LockerUploadRequest>::push_back
template __declspec(noinline) void std::vector<LockerUploadRequest>::push_back(const LockerUploadRequest &);

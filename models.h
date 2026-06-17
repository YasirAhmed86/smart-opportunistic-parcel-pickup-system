#ifndef MODELS_H
#define MODELS_H

#include <string>
#include <vector>

struct Coordinate {
    std::string name;
    double latitude;
    double longitude;
};

struct Van {
    int vanId;
    std::string companyName;
    std::string driverName;
    std::string driverPhone;
    std::string startTime;
    std::string endTime;
    std::vector<Coordinate> route;
    int capacityTotal;
    int capacityUsed;

    int availableCapacity() const {
        return capacityTotal - capacityUsed;
    }
};

struct PickupRequest {
    int requestId;

    std::string customerName;
    std::string phoneNumber;
    std::string emailAddress;
    std::string customerAddress;

    std::string deliveryType;

    Coordinate pickupLocation;
    Coordinate dropoffLocation;

    int packageSize;
    std::string requestTime;

    double maxCustomerDropoffDistanceKm;
    double maxReceiverPickupDistanceKm;

    bool isFragile;
    bool inspectionConsent;
    bool prohibitedItemsConfirmed;
};

struct MatchResult {
    int vanIndex;
    Coordinate nearestRoutePoint;
    double distanceKm;
    double score;
};

#endif
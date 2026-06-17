#ifndef MATCHING_ENGINE_H
#define MATCHING_ENGINE_H

#include "models.h"
#include <vector>
#include <utility>

// Converts degrees to radians for distance calculation.
double degreesToRadians(double degrees);

// Calculates distance between two geographic coordinates using the Haversine formula.
double haversineDistanceKm(const Coordinate& pointA, const Coordinate& pointB);

// Checks whether a customer request time is inside the van's working time window.
bool isVanActiveAtRequestTime(const Van& van, const std::string& requestTime);

// Finds the closest point on a van route to the customer's pickup location.
std::pair<Coordinate, double> findNearestRoutePoint(
    const Van& van,
    const Coordinate& pickupLocation
);

// Calculates the matching score.
// Lower score means better candidate.
double calculateScore(
    double distanceKm,
    int availableCapacity
);

// Finds and ranks suitable vans for the customer pickup request.
std::vector<MatchResult> findCandidateVans(
    const std::vector<Van>& vans,
    const PickupRequest& request,
    double maxDistanceKm
);

#endif

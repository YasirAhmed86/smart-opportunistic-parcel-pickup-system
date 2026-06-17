#include "matching_engine.h"
#include <algorithm>
#include <cmath>

const double EARTH_RADIUS_KM = 6371.0;
const double PI_VALUE = 3.14159265358979323846;

// Converts degrees to radians.
double degreesToRadians(double degrees) {
    return degrees * PI_VALUE / 180.0;
}

// Calculates geographic distance using the Haversine formula.
double haversineDistanceKm(
    const Coordinate& pointA,
    const Coordinate& pointB
) {
    double lat1 = degreesToRadians(pointA.latitude);
    double lon1 = degreesToRadians(pointA.longitude);

    double lat2 = degreesToRadians(pointB.latitude);
    double lon2 = degreesToRadians(pointB.longitude);

    double dLat = lat2 - lat1;
    double dLon = lon2 - lon1;

    double value =
        pow(sin(dLat / 2), 2) +
        cos(lat1) * cos(lat2) *
        pow(sin(dLon / 2), 2);

    double centralAngle =
        2 * atan2(sqrt(value), sqrt(1 - value));

    return EARTH_RADIUS_KM * centralAngle;
}

// Checks if request time is inside van working hours.
bool isVanActiveAtRequestTime(
    const Van& van,
    const std::string& requestTime
) {
    return requestTime >= van.startTime &&
           requestTime <= van.endTime;
}

// Finds nearest point on van route.
std::pair<Coordinate, double> findNearestRoutePoint(
    const Van& van,
    const Coordinate& pickupLocation
) {
    Coordinate nearestPoint = van.route.front();

    double shortestDistance =
        haversineDistanceKm(
            pickupLocation,
            nearestPoint
        );

    for (const Coordinate& routePoint : van.route) {

        double distance =
            haversineDistanceKm(
                pickupLocation,
                routePoint
            );

        if (distance < shortestDistance) {
            shortestDistance = distance;
            nearestPoint = routePoint;
        }
    }

    return {nearestPoint, shortestDistance};
}

// Lower score = better candidate.
double calculateScore(
    double distanceKm,
    int availableCapacity
) {
    double capacityBonus =
        availableCapacity * 0.05;

    return distanceKm - capacityBonus;
}

// Main matching algorithm.
std::vector<MatchResult> findCandidateVans(
    const std::vector<Van>& vans,
    const PickupRequest& request,
    double maxDistanceKm
) {

    std::vector<MatchResult> candidates;

    for (size_t i = 0; i < vans.size(); ++i) {

        const Van& van = vans[i];

        // Skip inactive vans.
        if (!isVanActiveAtRequestTime(
                van,
                request.requestTime
            )) {
            continue;
        }

        // Skip vans with insufficient capacity.
        if (van.availableCapacity() <
            request.packageSize) {
            continue;
        }

        auto [nearestPoint, distanceKm] =
            findNearestRoutePoint(
                van,
                request.pickupLocation
            );

        // Only keep nearby vans.
        if (distanceKm <= maxDistanceKm) {

            double score =
                calculateScore(
                    distanceKm,
                    van.availableCapacity()
                );

            candidates.push_back({
                static_cast<int>(i),
                nearestPoint,
                distanceKm,
                score
            });
        }
    }

    // Sort by best score.
    std::sort(
        candidates.begin(),
        candidates.end(),
        [](const MatchResult& a,
           const MatchResult& b) {

            return a.score < b.score;
        }
    );

    return candidates;
}
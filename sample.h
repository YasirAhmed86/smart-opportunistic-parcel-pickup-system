#ifndef SAMPLE_DATA_H
#define SAMPLE_DATA_H

#include "models.h"
#include <vector>

// Creates the simulated courier vans operating in Siena.
std::vector<Van> createSampleVans();

// Creates one example customer pickup request for testing.
PickupRequest createSamplePickupRequest();

#endif

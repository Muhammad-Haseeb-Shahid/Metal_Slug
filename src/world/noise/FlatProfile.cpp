#include "../../../include/world/noise/FlatProfile.h"

FlatProfile::FlatProfile()
{
    scale = 200.0f; // wide scale spreads noise features over large distances
    octaves = 3; // three layers are enough for subtle variation
    persistence = 0.28f; // fast decay means very smooth output
    amplitude = 0.7f; // compressed amplitude keeps height range narrow
    sea_level = 0.70f; // higher threshold creates shallower seas
}

FlatProfile::~FlatProfile()
{
}

float FlatProfile::get_scale() const { return scale;} // returns noise scale
int FlatProfile::get_octaves() const { return octaves; } // returns noise octaves
float FlatProfile::get_persistence() const { return persistence; } // returns noise persistence
float FlatProfile::get_amplitude() const { return amplitude; } // returns noise amplitude
float FlatProfile::get_sea_level() const { return sea_level; } // returns sea level threshold

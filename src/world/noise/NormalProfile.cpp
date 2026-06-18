#include "../../../include/world/noise/NormalProfile.h"

NormalProfile::NormalProfile()
{
    scale = 100.0f; // balanced scale produces typical terrain
    octaves = 4; // four octave layers match default fractal noise
    persistence = 0.5f; // standard persistence decay
    amplitude = 1.0f; // unit amplitude keeps terrain height in reference range
    sea_level = 0.75f; // standard sea level puts ocean in bottom third
}

NormalProfile::~NormalProfile()
{
}

float NormalProfile::get_scale() const { return scale;  } // returns noise scale
int NormalProfile::get_octaves() const { return octaves; } // returns noise octaves
float NormalProfile::get_persistence() const { return persistence; } // returns noise persistence
float NormalProfile::get_amplitude() const { return amplitude;  } // returns noise amplitude
float NormalProfile::get_sea_level() const { return sea_level; } // returns sea level threshold

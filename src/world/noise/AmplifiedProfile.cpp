#include "../../../include/world/noise/AmplifiedProfile.h"

AmplifiedProfile::AmplifiedProfile()
{
    scale = 45.0f; // tight scale produces jagged peaks
    octaves = 6; // six layers produce fine mountain detail
    persistence = 0.62f; // slow decay keeps upper octaves influential
    amplitude = 1.5f; // tall amplitude pushes peaks higher
    sea_level = 0.85f; // lower sea level keeps mountain base visible
}

AmplifiedProfile::~AmplifiedProfile()
{
}

float AmplifiedProfile::get_scale() const { return scale; } // returns noise scale
int   AmplifiedProfile::get_octaves() const { return octaves; } // returns noise octaves
float AmplifiedProfile::get_persistence() const { return persistence; } // returns noise persistence
float AmplifiedProfile::get_amplitude() const { return amplitude; } // returns noise amplitude
float AmplifiedProfile::get_sea_level() const { return sea_level; } // returns sea level threshold

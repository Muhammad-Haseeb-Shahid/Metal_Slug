#pragma once
#include "NoiseProfile.h"

// amplified profile dramatic mountain peaks and deep ocean trenches
// plains biome remains roughly the same while the extremes are exaggerated
class AmplifiedProfile : public NoiseProfile
{
public:
    AmplifiedProfile();
    ~AmplifiedProfile();

    float get_scale()       const override;
    int   get_octaves()     const override;
    float get_persistence() const override;
    float get_amplitude()   const override;
    float get_sea_level()   const override;

private:
    float scale;
    int   octaves;
    float persistence;
    float amplitude;
    float sea_level;
};

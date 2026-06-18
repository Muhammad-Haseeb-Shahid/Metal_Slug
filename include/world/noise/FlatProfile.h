#pragma once
#include "NoiseProfile.h"

// flat profile gentle rolling hills with shallow seas and no dramatic peaks
// ideal for wide traversable plains with predictable terrain layout
class FlatProfile : public NoiseProfile
{
public:
    FlatProfile();
    ~FlatProfile();

    float get_scale() const override;
    int   get_octaves() const override;
    float get_persistence() const override;
    float get_amplitude()  const override;
    float get_sea_level()  const override;

private:
    float scale;
    int   octaves;
    float persistence;
    float amplitude;
    float sea_level;
};

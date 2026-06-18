#pragma once
#include "NoiseProfile.h"

// normal profile. balanced terrain with moderate hills and standard sea depth
// the reference distribution where peaks and oceans are uniformly spread
class NormalProfile : public NoiseProfile
{
public:
    NormalProfile();
    ~NormalProfile();

    float get_scale() const override;
    int   get_octaves()  const override;
    float get_persistence() const override;
    float get_amplitude() const override;
    float get_sea_level() const override;

private:
    float scale;
    int   octaves;
    float persistence;
    float amplitude;
    float sea_level;
};

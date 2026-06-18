#pragma once

// abstract base for noise configuration profiles used in campaign level generation
// concrete subclasses define terrain character  through  virtual getters
// caller uses ProfileFactory to create one polymorphically at runtime
class NoiseProfile
{
public:
    virtual ~NoiseProfile() {}

    // horizontal sampling scale.... larger value spreads features over more blocks
    virtual float get_scale() const = 0;

    // number of fractal octave layers stacked on top of each other
    virtual int   get_octaves() const = 0;

    // amplitude decay multiplier between successive octaves lower = smoother
    virtual float get_persistence() const = 0;

    // vertical stretch applied to the final normalized height output
    virtual float get_amplitude() const = 0;

    // normalized y fraction below which the ocean biome begins (0.0 - 1.0)
    virtual float get_sea_level() const = 0;
};

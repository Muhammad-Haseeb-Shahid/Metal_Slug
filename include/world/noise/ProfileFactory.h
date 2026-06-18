#pragma once
#include "NoiseProfile.h"

// integer constants that identify each concrete profile type
// pass one of these to ProfileFactory::create() to get the right subclass
const int PROFILE_NORMAL    = 0;
const int PROFILE_AMPLIFIED = 1;
const int PROFILE_FLAT      = 2;

// factory that constructs noise profile objects polymorphically at runtime
// the caller owns the returned pointer and must delete it when done
class ProfileFactory
{
public:
    // allocates and returns the correct NoiseProfile subclass for the given type
    // falls back to NormalProfile for any unrecognised type value
    static NoiseProfile* create(int type);
};

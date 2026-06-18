#include "../../../include/world/noise/ProfileFactory.h"
#include "../../../include/world/noise/NormalProfile.h"
#include "../../../include/world/noise/AmplifiedProfile.h"
#include "../../../include/world/noise/FlatProfile.h"

NoiseProfile* ProfileFactory::create(int type)
{
    if (type == PROFILE_AMPLIFIED) // checks if amplified profile is requested
    {
        return new AmplifiedProfile(); // returns new amplified profile instance
    }
    if (type == PROFILE_FLAT) // checks if flat profile is requested
    {
        return new FlatProfile(); // returns new flat profile instance
    }
    
    return new NormalProfile(); // defaults to normal profile for unknown values
}

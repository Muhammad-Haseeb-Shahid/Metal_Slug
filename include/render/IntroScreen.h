#pragma once

#include <SFML/Graphics.hpp>

using namespace sf;

class IntroScreen
{
private:

    //  array of textures, one for each frame, to bypass hardware size limits
    Texture** textures;

    //  sprite that renders each frame at full screen size
    Sprite frame_sprite;

    //  current frame index being displayed
    int current_frame;

    //  accumulator for frame timing
    float frame_timer;

    //  how long each frame stays on screen
    float frame_duration;

    //  total number of frames in the sequence
    int frame_count;

    //  flag set once the final frame has been reached
    bool finished;

    //  initial delay before starting playback
    float start_delay;

    //  width of each individual frame in the sprite sheet
    int frame_width;

    //  height of each individual frame in the sprite sheet
    int frame_height;

public:

    //  constructor sets all pointers and flags to safe defaults
    IntroScreen();

    //  destructor cleans up heap-allocated texture and animation
    ~IntroScreen();

    //  loads the sprite sheet, calculates frame count, and sets up animation
    bool load(const char* file_path, int fw, int fh, float fps);

    //  advances the animation by delta_time and marks finished when done
    void update(float delta_time);

    //  draws the current animation frame stretched to fill the screen
    void draw(RenderWindow& window);

    //  returns true once the last frame has been displayed and playback stopped
    bool is_finished() const;

    //  sets initial delay in seconds
    void set_delay(float seconds) { start_delay = seconds; }
};

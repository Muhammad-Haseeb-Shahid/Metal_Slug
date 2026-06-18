#pragma once

#include <SFML/Graphics.hpp>

using namespace sf;

class Animation
{
private:

    // array of rectangles defining each frame's position in the sprite sheet
    IntRect* frames;

    // total number of frames in this animation
    int frame_count;

    // index of the currently active frame
    int current_frame;

    // timer that accumulates delta time until frame duration is reached
    float frame_timer;

    // how long each frame should display before advancing
    float frame_duration;

    // flag to control whether animation is currently playing
    bool is_playing;

    // flag to determine if animation loops or stops at end
    bool is_looping;

    int frame_width;
    int frame_height;

public:
    int get_frame_width() const { return frame_width; }
    int get_frame_height() const { return frame_height; }

    // constructor initializes all members to safe default values
    Animation();

    // destructor frees the dynamically allocated frame array
    ~Animation();

    // allocates frame array and sets width/height for all frames at once
    void setup_frames(int count, float duration, int width, int height);

    // sets the x/y position of a specific frame within the sprite sheet
    void set_frame_position(int index, int x, int y);

    //  helper to setup a single row of frames quickly
    void setup_single_row(int count, float duration, int width, int height, int start_x = 0, int y = 0);

    // advances the animation state based on elapsed time
    void update(float delta_time);

    // applies the current frame's rectangle to the given sprite
    void apply_to_sprite(Sprite& sprite);

    // starts the animation playing from current frame
    void play();

    // pauses the animation without resetting frame index
    void stop();

    // resets frame index and timer back to start
    void reset();

    // enables or disables looping behavior for this animation
    void set_looping(bool loop);

    bool get_is_playing() const;
    int get_current_frame() const;
    void set_frame_duration(float duration) { frame_duration = duration; }

    // returns true if animation finished and is not looping
    bool is_finished() const;
};
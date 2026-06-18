#include "../../include/render/Animation.h"

Animation::Animation()
{
    // start with no frames allocated to avoid dangling pointer
    frames = nullptr;

    // zero frames means animation is empty until setup is called
    frame_count = 0;

    // start at first frame index by default
    current_frame = 0;

    // timer starts at zero so first frame displays immediately
    frame_timer = 0.0f;

    // default frame duration gives a reasonable animation speed
    frame_duration = 0.1f;

    // animation starts paused until play() is explicitly called
    is_playing = false;

    // looping is enabled by default for most character animations
    is_looping = true;
}

Animation::~Animation()
{
    // only delete if memory was actually allocated
    if (frames != nullptr)
    {
        // free the array of IntRect objects
        delete[] frames;

        // null the pointer to prevent accidental reuse
        frames = nullptr;
    }
}

void Animation::setup_frames(int count, float duration, int width, int height)
{
    // store how many frames this animation will have
    this->frame_count = count;
    this->frame_duration = duration;
    this->frame_width = width;
    this->frame_height = height;

    if (frames != nullptr) delete[] frames;

    // allocate array on heap since frame count is dynamic
    frames = new IntRect[count];

    // initialize each frame with common dimensions
    for (int i = 0; i < count; ++i)
    {
        // set width for this frame's rectangle
        frames[i].width = width;

        // set height for this frame's rectangle
        frames[i].height = height;
    }
}

void Animation::set_frame_position(int index, int x, int y)
{
    // only set position if index is within valid range
    if (index >= 0 && index < frame_count)
    {
        // set left edge of rectangle to x position in sprite sheet
        frames[index].left = x;

        // set top edge of rectangle to y position in sprite sheet
        frames[index].top = y;
    }
}

void Animation::setup_single_row(int count, float duration, int width, int height, int start_x, int y)
{
    // use base setup to allocate memory and set sizes
    setup_frames(count, duration, width, height);

    // loop through each frame and calculate horizontal position automatically
    // formula: frame_index * frame_width + start_offset
    for (int i = 0; i < count; ++i)
    {
        set_frame_position(i, start_x + (i * width), y);
    }
}

void Animation::update(float delta_time)
{
    // skip update if animation is paused or has no frames
    if (!is_playing || frame_count <= 0) return;

    // accumulate elapsed time toward next frame change
    frame_timer += delta_time;

    // check if enough time has passed to advance to next frame
    if (frame_timer >= frame_duration)
    {
        // reset timer for next frame cycle
        frame_timer = 0.0f;

        // move to next frame index
        current_frame++;

        // check if we've reached the end of the animation
        if (current_frame >= frame_count)
        {
            // if looping, wrap back to first frame
            if (is_looping)
            {
                current_frame = 0;
            }
            // if not looping, stay on last frame and stop playing
            else
            {
                current_frame = frame_count - 1;
                is_playing = false;
            }
        }
    }
}

void Animation::apply_to_sprite(Sprite& sprite)
{
    // only apply if frames exist and current index is valid
    if (frames != nullptr && current_frame >= 0 && current_frame < frame_count)
    {
        // set sprite's texture rectangle to current frame's bounds
        sprite.setTextureRect(frames[current_frame]);
    }
}

void Animation::play()
{
    // mark animation as active so update() will advance frames
    is_playing = true;
}

void Animation::stop()
{
    // pause animation without resetting frame position
    is_playing = false;
}

void Animation::reset()
{
    // return to first frame index
    current_frame = 0;

    // clear timer so first frame displays full duration
    frame_timer = 0.0f;
}

void Animation::set_looping(bool loop)
{
    // store whether animation should repeat or stop at end
    is_looping = loop;
}

bool Animation::is_finished() const
{
    // animation is finished if stopped and on last frame
    return !is_playing && current_frame == frame_count - 1;
}

bool Animation::get_is_playing() const
{
    return is_playing;
}

int Animation::get_current_frame() const
{
    return current_frame;
}
#include "../../include/render/Camera.h"
using namespace std;

Camera::Camera(float w, float h, float lvl_w, float lvl_h)
{
    view_width = w; // store viewport width
    view_height = h; // store viewport height
    level_width_px = lvl_w; // store total level width in pixels
    level_height_px = lvl_h; // store total level height in pixels

    view.setSize(view_width, view_height); // configure sfml view size
    view.setCenter(view_width / 2.0f, view_height / 2.0f); // center view initially
}

void Camera::follow(float target_x, float target_y) // updates view position based on target
{
    float new_x = view.getCenter().x; // get current view center x
    float new_y = view.getCenter().y; // get current view center y

    float view_left = new_x - (view_width / 2.0f); // calculate left edge of view
    float forward_boundary = view_left + (view_width * 0.50f); // set threshold for moving right
    float backward_boundary = view_left + (view_width * 0.25f); // set threshold for moving left

    if (target_x > forward_boundary) // check if target moved too far right
        new_x += target_x - forward_boundary; // shift view right to follow
    else if (target_x < backward_boundary) // check if target moved too far left
        new_x -= backward_boundary - target_x; // shift view left to follow

    new_y = target_y; // lock vertical view to target

    if (new_x < view_width / 2.0f) // clamp left boundary
        new_x = view_width / 2.0f; // prevent seeing outside level start
    if (new_x > level_width_px - view_width / 2.0f) // clamp right boundary
        new_x = level_width_px - view_width / 2.0f; // prevent seeing outside level end

    // If the level is shorter than the viewport, allow vertical follow
    // instead of hard locking Y to a single center value.
    if (level_height_px > view_height) // check if level is taller than screen
    {
        if (new_y < view_height / 2.0f) // clamp top boundary
            new_y = view_height / 2.0f; // prevent seeing above level
        if (new_y > level_height_px - view_height / 2.0f) // clamp bottom boundary
            new_y = level_height_px - view_height / 2.0f; // prevent seeing below level
    }

    view.setCenter(new_x, new_y); // apply new center coordinates to view
}

void Camera::update_bounds(float lvl_w, float lvl_h) // updates level dimensions dynamically
{
    level_width_px = lvl_w; // store new width
    level_height_px = lvl_h; // store new height
}

View& Camera::get_view() // returns reference to sfml view object
{
    return view; // provide access for window rendering
}

float Camera::getX() // returns left edge coordinate of view
{
    return view.getCenter().x - view.getSize().x / 2.0f; // calculate left bound
}

float Camera::getY() // returns top edge coordinate of view
{
    return view.getCenter().y - view.getSize().y / 2.0f; // calculate top bound
}
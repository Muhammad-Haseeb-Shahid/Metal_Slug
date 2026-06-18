#pragma once

#include <SFML/Graphics.hpp>

using namespace sf;

class Hud
{
private:
    //  raw pointer to font so we can manage memory manually
    Font* font_ptr;
    //  text objects for displaying player info score and debug messages
    Text info_text;
    Text score_text;
    Text debug_text;
    Text enemies_text;
    Text arms_text;
    Text bombs_text;
    // heart texture and sprite for life display
    Texture* heart_texture_ptr;
    Sprite heart_sprite;
    int current_lives;
    int screen_x;
    int screen_y;

    // heart animation state for each life
    struct HeartState {
        int current_frame; // 0=empty, 1=full, 2=3/4, 3=1/2, 4=1/4
        float timer;
        bool is_animating;
    };
    HeartState heart_states[10]; // max 10 hearts

    // helper to configure a text object
    void setup_text(Text& text, int size, Color color, float x, float y);

public:
    Hud(int w, int h);
    ~Hud();

    //  load a font file and return true if successful
    bool load_font(const char* file_path);
    // update info text and handle heart animations
    void update(float delta_time);

    // update the info text with current player position and lives
    void update_info(float pos_x, float pos_y, bool is_alive, int lives, int weapon_type, int bombs);
    //  update the score text with the current score value
    void update_score(int current_score);
    //  set the debug text string for diagnostic feedback
    void set_debug_text(const char* text);
    //  update enemies left display
    void set_enemies_left(int count);
    //  draw all hud text elements to the window using default view
    void draw(RenderWindow& window);
};
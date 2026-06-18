#include "../../include/render/Hud.h"
#include "../../include/core/Entity.h"
using namespace std;

const char* int_to_cstr(int value) { // converts integer to string buffer

    static char buf[16]; // static buffer to hold result
    char* p = buf + sizeof(buf) - 1; // point to end of buffer
    *p = '\0'; // null terminate
    bool neg = value < 0; // check if negative
    unsigned int v = neg ? -value : value; // work with positive magnitude
    do {
        *--p = '0' + (v % 10); // extract last digit and store
        v /= 10; // remove last digit
    } while (v); // continue until zero
    if (neg) *--p = '-'; // add minus sign if needed
    return p; // return pointer to start of string
}

int append(char* dest, int pos, const char* src) { // appends string to buffer at position
    while (*src) { // loop through source characters
        dest[pos++] = *src++; // copy character and advance
    }
    dest[pos] = 0; // null terminate result
    return pos; // return new position index
}


Hud::Hud(int w, int h) // constructor initializes hud elements
{
    screen_x = w; // store screen width
    screen_y = h; // store screen height
    font_ptr = nullptr; // initialize font pointer to null
    // load heart animation sheet
    heart_texture_ptr = new Texture(); // allocate heart texture object
    heart_texture_ptr->loadFromFile("resources/ui/heart.png"); // load heart sprite sheet
    heart_sprite.setTexture(*heart_texture_ptr); // assign texture to sprite
    heart_sprite.setScale(3.0f, 3.0f); // scale up hearts for visibility
    current_lives = 0; // initialize life counter

    // init all heart states to full
    for (int i = 0; i < 10; ++i) // loop through max possible lives
    {
        heart_states[i].current_frame = 1; // index 1 is full heart
        heart_states[i].timer = 0.0f; // reset animation timer
        heart_states[i].is_animating = false; // clear animation flag
    }
}

Hud::~Hud() // destructor cleans up hud resources
{
    // cleanup hud resources
    if (font_ptr != nullptr) delete font_ptr; // free font memory
    if (heart_texture_ptr != nullptr) delete heart_texture_ptr; // free heart texture memory
}

void Hud::setup_text(Text& text, int size, Color color, float x, float y) // configures text element
{
    text.setFont(*font_ptr); // link text to loaded font
    text.setCharacterSize(size); // set font size
    text.setFillColor(color); // set text color
    text.setPosition(x, y); // set screen position
}

bool Hud::load_font(const char* file_path) // loads font file for text rendering
{
    //  cleanup previous font if already loaded to prevent memory leaks
    if (font_ptr != nullptr) // check if font exists
    {
        delete font_ptr; // free old font
    }

    //  allocate new font object for the hud
    font_ptr = new Font(); // create new font instance

    //  attempt to load font from the provided file path
    if (font_ptr->loadFromFile(file_path)) // try loading file
    {
        //  configure text elements and link them to the new font
        setup_text(info_text, 16, Color::White, 10.0f, 10.0f); // setup coords display
        setup_text(score_text, 16, Color::Yellow, 10.0f, 30.0f); // setup score display
        setup_text(debug_text, 14, Color::Green, 10.0f, 50.0f); // setup debug info
        setup_text(enemies_text, 14, Color::White, 10.0f, 70.0f); // setup enemy count
        setup_text(arms_text, 20, Color::Red, (float)screen_x / 2.0f - 50.0f, 10.0f); // setup weapon name
        setup_text(bombs_text, 20, Color::Yellow, (float)screen_x / 2.0f - 50.0f, 40.0f); // setup grenade count

        return true; // return success
    }
    else
    {
        //  even on failure, link text to the new (empty) font to avoid dangling pointers
        info_text.setFont(*font_ptr); // link info text
        score_text.setFont(*font_ptr); // link score text
        return false; // return failure
    }
}

void Hud::update(float delta_time) // updates animated hud elements
{
    // process heart animations
    for (int i = 0; i < 10; ++i) // loop through all heart slots
    {
        if (heart_states[i].is_animating) // check if this heart is changing
        {
            heart_states[i].timer += delta_time; // advance animation timer
            if (heart_states[i].timer >= 0.1f) // check if frame should change
            {
                heart_states[i].timer = 0.0f; // reset timer
                // sequence 1,2,3,4,0
                if (heart_states[i].current_frame == 1) heart_states[i].current_frame = 2; // full to half
                else if (heart_states[i].current_frame == 2) heart_states[i].current_frame = 3; // half to emptying
                else if (heart_states[i].current_frame == 3) heart_states[i].current_frame = 4; // emptying to gone
                else if (heart_states[i].current_frame == 4)
                {
                    heart_states[i].current_frame = 0; // set to empty
                    heart_states[i].is_animating = false; // stop animation
                }
            }
        }
    }
}

void Hud::update_info(float pos_x, float pos_y, bool is_alive, int lives, int weapon_type, int bombs) // updates text displays
{
    if (font_ptr == nullptr) // check if font loaded
    {
        return; // abort if no font
    }

    //  trigger heart loss animation
    if (lives < current_lives && lives >= 0 && lives < 10) // check if life was lost
    {
        heart_states[lives].is_animating = true; // start animation for lost heart
        heart_states[lives].timer = 0.0f; // reset timer
    }
    //  reset hearts if lives restored
    else if (lives > current_lives) // check if life was gained
    {
        for (int i = 0; i < lives; ++i) // loop through active lives
        {
            heart_states[i].current_frame = 1; // set to full heart
            heart_states[i].is_animating = false; // stop animation
        }
    }

    current_lives = lives; // update stored life count
    //  update position display with capital case labels
    char info_buf[64]; // buffer for coordinate string
    int pos = 0; // string position index
    pos = append(info_buf, pos, "X: "); // add x label
    pos = append(info_buf, pos, int_to_cstr((int)pos_x)); // add x value
    pos = append(info_buf, pos, "  Y: "); // add y label
    pos = append(info_buf, pos, int_to_cstr((int)pos_y)); // add y value
    info_text.setString(info_buf); // update sfml text object

    // Weapon name mapping
    const char* weapon_name = "PISTOL"; // default weapon name
    if (weapon_type == 1) weapon_name = "H.M.G."; // hmg name
    else if (weapon_type == 2) weapon_name = "R.LAUNCHER"; // rocket name
    else if (weapon_type == 3) weapon_name = "FLAMETHROWER"; // flame name
    else if (weapon_type == 4) weapon_name = "LASER"; // laser name

    char arms_buf[32]; // buffer for weapon string
    pos = 0; // reset index
    pos = append(arms_buf, pos, "ARMS: "); // add label
    pos = append(arms_buf, pos, weapon_name); // add weapon name
    arms_text.setString(arms_buf); // update sfml text object

    char bombs_buf[32]; // buffer for grenade string
    pos = 0; // reset index
    pos = append(bombs_buf, pos, "BOMBS: "); // add label
    pos = append(bombs_buf, pos, int_to_cstr(bombs)); // add count
    bombs_text.setString(bombs_buf); // update sfml text object


    // Center align using MyRect 
    MyRect arms_bounds(0.0f, 0.0f, arms_text.getLocalBounds().width, arms_text.getLocalBounds().height); // get weapon text size
    arms_text.setPosition((float)screen_x / 2.0f - arms_bounds.width / 2.0f, 10.0f); // center horizontally
    MyRect bombs_bounds(0.0f, 0.0f, bombs_text.getLocalBounds().width, bombs_text.getLocalBounds().height); // get bomb text size
    bombs_text.setPosition((float)screen_x / 2.0f - bombs_bounds.width / 2.0f, 40.0f); // center horizontally
}

void Hud::update_score(int current_score) // updates score display
{
    if (font_ptr == nullptr) return; // check if font loaded

    char score_buf[48]; // buffer for score string
    int pos = 0; // reset index
    pos = append(score_buf, pos, "S C O R E: "); // add label
    pos = append(score_buf, pos, int_to_cstr(current_score)); // add value
    score_text.setString(score_buf); // update sfml text object
}

void Hud::set_debug_text(const char* text) // updates debug message
{
    if (font_ptr == nullptr) return; // check if font loaded
    //  update diagnostic text element with provided string
    debug_text.setString(text); // set debug string
}

void Hud::set_enemies_left(int count) // updates enemy counter
{
    if (font_ptr == nullptr) return; // check if font loaded
    char buf[32]; // buffer for enemy string
    int p = 0; // reset index
    p = append(buf, p, "ENEMIES: "); // add label
    p = append(buf, p, int_to_cstr(count)); // add count
    enemies_text.setString(buf); // update sfml text object
}

void Hud::draw(RenderWindow& window) // renders all hud elements
{
    if (font_ptr != nullptr) // check if font loaded
    {
        window.draw(info_text); // draw coordinates
        window.draw(score_text); // draw score
        window.draw(debug_text); // draw debug info
        window.draw(enemies_text); // draw enemy count
        window.draw(arms_text); // draw weapon name
        window.draw(bombs_text); // draw grenade count
    }

    // draw heart icons
    for (int i = 0; i < 10; ++i) // loop through heart slots
    {
        // draw if life exists or still animating/dead
        if (i < current_lives || heart_states[i].is_animating || (i == current_lives && heart_states[i].current_frame == 0)) // check visibility condition
        {
            heart_sprite.setTextureRect(IntRect(heart_states[i].current_frame * 16, 0, 16, 16)); // select frame from sheet
            heart_sprite.setPosition((float)screen_x - 60.0f - ((float)i * 50.0f), 10.0f); // position in top right
            window.draw(heart_sprite); // draw heart sprite
        }
    }
}
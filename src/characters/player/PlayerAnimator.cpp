// Pixel-perfect animation loader for all Metal Slug player characters.
// Uses hardcoded frame data derived from measured PNG dimensions.

#include "../../../include/characters/player/PlayerAnimator.h"
#include <iostream>


// path building helpers 

static void str_append(char* dest, int& pos, const char* src)
{
    if (!src) return;
    while (*src)
        dest[pos++] = *src++;
}

// map state index -> filename token

static const char* state_to_name(int state)
{
    switch (state)
    {
        case P_IDLE:    return "idle";
        case P_RUN:     return "run";
        case P_JUMP:    return "jump";
        case P_FIRE:    return "fire";
        case P_GRENADE:   return "grenade";
        case P_MELEE:    return "melee";
        case P_CFIRE:    return "cfire";
        case P_CGRENADE:  return "cgrenade";
        case P_CMELEE:   return "cmelee";
        case P_CROUCH:   return "crouch";
        case P_UPFIRE:   return "upfire";
        case P_UPIDLE:   return "upidle";
        case P_SWIM:     return "swim";
        case P_SWIMIDLE:  return "swimidle";
        case P_FATIDLE:  return "fatidle";
        case P_FATWALK:  return "fatwalk";
        case P_MUMMYIDLE: return "mummyidle";
        case P_MUMMYWALK: return "mummywalk";
        default:   return nullptr;
    }
}


// Hardcoded frame data table:
// Each entry encodes the measured { totalW, frameH, frameCount, frameW }
// derived from the PNG dimensions using Round(W/H) as frame count.
// The category strings match directory names: "leg","gun","hmg","flame"

struct FrameEntry
{
    const char* character;  // "Marco","Tarma","Eri","Fiolina"
    const char* category;   // "leg","gun","hmg","flame"
    int         state;      // P_ constant
    int         frame_w;    // pixel width of one frame
    int         frame_h;    // pixel height of one frame
    int         frame_count;
    float       duration;   // seconds per frame
    bool        loops;
};

static const FrameEntry FRAME_TABLE[] =
{
    // ---- MARCO / leg -------------------------------------------------------
    { "Marco","leg", P_IDLE, 21, 16,  1, 0.15f, true  },
    { "Marco","leg", P_RUN,  19, 20,  8, 0.08f, true  },
    { "Marco","leg", P_JUMP, 22, 21,  9, 0.07f, false },
    { "Marco","leg", P_SWIM, 24, 24, 20, 0.08f, true  },
    { "Marco","leg", P_SWIMIDLE, 16, 18,  6, 0.12f, true  },
    { "Marco","leg", P_FATIDLE, 12, 16,  2, 0.15f, true  },
    { "Marco","leg", P_FATWALK, 18, 18, 17, 0.08f, true  },
    { "Marco","leg", P_MUMMYIDLE, 15, 25,  1, 0.15f, true  },
    { "Marco","leg", P_MUMMYWALK, 24, 25, 15, 0.10f, true  },

    // ---- MARCO / gun -------------------------------------------------------
    { "Marco","gun", P_IDLE, 30, 29,  4, 0.15f, true  },
    { "Marco","gun", P_RUN, 29, 29, 13, 0.08f, true  },
    { "Marco","gun", P_JUMP,  38, 35,  5, 0.10f, false },
    { "Marco","gun", P_FIRE,  22, 23,  7, 0.06f, false },
    { "Marco","gun", P_GRENADE, 30, 29,  7, 0.10f, false },
    { "Marco","gun", P_MELEE,  45, 49,  6, 0.08f, false },
    { "Marco","gun", P_CFIRE, 26, 27,  6, 0.06f, false },
    { "Marco","gun", P_CGRENADE, 28, 28,  9, 0.10f, false },
    { "Marco","gun", P_CMELEE, 33, 33, 10, 0.08f, false },
    { "Marco","gun", P_CROUCH, 22, 24,  6, 0.12f, true  },
    { "Marco","gun", P_UPFIRE,   66, 64,  3, 0.10f, true  },
    { "Marco","gun", P_UPIDLE,   29, 26,  4, 0.15f, true  },

    // ---- MARCO / hmg -------------------------------------------------------
    { "Marco","hmg", P_IDLE, 39, 44,  4, 0.15f, true  },
    { "Marco","hmg", P_RUN,   42, 42, 12, 0.08f, true  },
    { "Marco","hmg", P_JUMP,   52, 54,  5, 0.10f, false },
    { "Marco","hmg", P_FIRE,   29, 30,  9, 0.06f, false },
    { "Marco","hmg", P_GRENADE, 42, 42,  7, 0.10f, false },
    { "Marco","hmg", P_MELEE,  57, 53,  5, 0.08f, false },
    { "Marco","hmg", P_CFIRE, 26, 27, 10, 0.06f, false },
    { "Marco","hmg", P_CGRENADE, 36, 36,  7, 0.10f, false },
    { "Marco","hmg", P_CMELEE, 35, 35,  9, 0.08f, false },
    { "Marco","hmg", P_CROUCH, 27, 27,  6, 0.12f, true  },
    { "Marco","hmg", P_UPFIRE, 58, 69,  2, 0.10f, true  },
    { "Marco","hmg", P_UPIDLE, 32, 33,  4, 0.15f, true  },

    // ---- MARCO / flame -----------------------------------------------------
    { "Marco","flame", P_IDLE, 30, 29,  5, 0.15f, true  },
    { "Marco","flame", P_RUN, 29, 29, 18, 0.08f, true  },
    { "Marco","flame", P_JUMP,  27, 28,  8, 0.10f, false },
    { "Marco","flame", P_FIRE,  26, 27,  9, 0.06f, false },
    { "Marco","flame", P_GRENADE, 30, 29,  8, 0.10f, false },
    { "Marco","flame", P_MELEE,  46, 48,  7, 0.08f, false },
    { "Marco","flame", P_CFIRE, 27, 28, 10, 0.06f, false },
    { "Marco","flame", P_CGRENADE, 33, 36,  8, 0.10f, false },
    { "Marco","flame", P_CMELEE, 34, 33, 12, 0.08f, false },
    { "Marco","flame", P_CROUCH, 23, 24,  7, 0.12f, true  },
    { "Marco","flame", P_UPFIRE,  96, 72,  1, 0.10f, true  },
    { "Marco","flame", P_UPIDLE,  40, 36,  3, 0.15f, true  },

    // ---- TARMA / leg -------------------------------------------------------
    { "Tarma","leg", P_IDLE, 21, 16,  1, 0.15f, true  },
    { "Tarma","leg", P_RUN,  19, 20,  8, 0.08f, true  },
    { "Tarma","leg", P_JUMP, 22, 22,  9, 0.07f, false },

    // ---- TARMA / gun -------------------------------------------------------
    { "Tarma","gun", P_IDLE,  31, 29,  4, 0.15f, true  },
    { "Tarma","gun", P_RUN,    31, 29,  6, 0.08f, true  },
    { "Tarma","gun", P_JUMP,   38, 35,  5, 0.10f, false },
    { "Tarma","gun", P_FIRE,    22, 23,  7, 0.06f, false },
    { "Tarma","gun", P_GRENADE,  28, 30,  7, 0.10f, false },
    { "Tarma","gun", P_MELEE, 44, 46,  6, 0.08f, false },
    { "Tarma","gun", P_CFIRE,  26, 27,  6, 0.06f, false },
    { "Tarma","gun", P_CGRENADE, 28, 28,  9, 0.10f, false },
    { "Tarma","gun", P_CMELEE,  32, 33, 10, 0.08f, false },
    { "Tarma","gun", P_CROUCH,  22, 24,  6, 0.12f, true  },
    { "Tarma","gun", P_UPFIRE, 66, 64,  3, 0.10f, true  },
    { "Tarma","gun", P_UPIDLE,  29, 26,  4, 0.15f, true  },

    // ---- ERI / leg ---------------------------------------------------------
    { "Eri","leg", P_IDLE, 20, 24,  1, 0.15f, true  },
    { "Eri","leg", P_RUN,  25, 25,  7, 0.08f, true  },
    { "Eri","leg", P_JUMP, 22, 23,  9, 0.07f, false },

    // ---- ERI / gun ---------------------------------------------------------
    { "Eri","gun", P_IDLE,  31, 29,  4, 0.15f, true  },
    { "Eri","gun", P_RUN,  27, 29,  7, 0.08f, true  },
    { "Eri","gun", P_JUMP, 33, 36,  6, 0.10f, false },
    { "Eri","gun", P_FIRE,   22, 22,  7, 0.06f, false },
    { "Eri","gun", P_GRENADE, 30, 30,  7, 0.10f, false },
    { "Eri","gun", P_MELEE,  46, 43,  6, 0.08f, false },
    { "Eri","gun", P_CFIRE,  31, 29,  5, 0.06f, false },
    { "Eri","gun", P_CGRENADE, 27, 28,  8, 0.10f, false },
    { "Eri","gun", P_CMELEE,   31, 32, 15, 0.08f, false },
    { "Eri","gun", P_CROUCH,   28, 27,  5, 0.12f, true  },
    { "Eri","gun", P_UPFIRE,   66, 64,  3, 0.10f, true  },
    { "Eri","gun", P_UPIDLE,   24, 24,  5, 0.15f, true  },

    // ---- FIOLINA / leg -----------------------------------------------------
    { "Fiolina","leg", P_IDLE, 20, 24,  1, 0.15f, true  },
    { "Fiolina","leg", P_RUN,  25, 26,  7, 0.08f, true  },
    { "Fiolina","leg", P_JUMP, 22, 23,  9, 0.07f, false },

    // ---- FIOLINA / gun -----------------------------------------------------
    { "Fiolina","gun", P_IDLE,     31, 29,  4, 0.15f, true  },
    { "Fiolina","gun", P_RUN,      31, 29,  6, 0.08f, true  },
    { "Fiolina","gun", P_JUMP,     32, 34,  6, 0.10f, false },
    { "Fiolina","gun", P_FIRE,     21, 20,  7, 0.06f, false },
    { "Fiolina","gun", P_GRENADE,  29, 29,  7, 0.10f, false },
    { "Fiolina","gun", P_MELEE,    46, 44,  6, 0.08f, false },
    { "Fiolina","gun", P_CFIRE,    25, 27,  6, 0.06f, false },
    { "Fiolina","gun", P_CGRENADE, 27, 28,  8, 0.10f, false },
    { "Fiolina","gun", P_CMELEE,   31, 32, 10, 0.08f, false },
    { "Fiolina","gun", P_CROUCH,   23, 25,  6, 0.12f, true  },
    { "Fiolina","gun", P_UPFIRE,   66, 64,  3, 0.10f, true  },
    { "Fiolina","gun", P_UPIDLE,   25, 23,  4, 0.15f, true  },

    // sentinel
    { nullptr, nullptr, -1, 0, 0, 0, 0.0f, false }
};


// Helper: compare two raw c-strings without <cstring>

static bool str_eq(const char* a, const char* b)
{
    while (*a && *b)
    {
        if (*a != *b) return false;
        ++a; ++b;
    }
    return (*a == '\0' && *b == '\0');
}


// Helper: look up frame data

static const FrameEntry* find_entry(const char* character, const char* category, int state)
{
    for (int i = 0; FRAME_TABLE[i].character; ++i)
    {
        const FrameEntry& e = FRAME_TABLE[i];
        if (str_eq(e.character, character) &&
            str_eq(e.category,  category)  &&
            e.state == state)
        {
            return &e;
        }
    }
    return nullptr;
}


// PlayerAnimationSet

PlayerAnimationSet::PlayerAnimationSet()
{
    for (int i = 0; i < (int)sizeof(character_name); ++i)
        character_name[i] = '\0';

    for (int i = 0; i < P_MAX_STATES; ++i)
    {
        leg_anims[i]    = nullptr;
        leg_textures[i] = nullptr;
        for (int j = 0; j < W_MAX_TYPES; ++j)
        {
            body_anims[j][i]    = nullptr;
            body_textures[j][i] = nullptr;
        }
    }
}

PlayerAnimationSet::~PlayerAnimationSet()
{
    for (int i = 0; i < P_MAX_STATES; ++i)
    {
        if (leg_anims[i])    { delete leg_anims[i];    leg_anims[i]    = nullptr; }
        if (leg_textures[i]) { delete leg_textures[i]; leg_textures[i] = nullptr; }
        for (int j = 0; j < W_MAX_TYPES; ++j)
        {
            if (body_anims[j][i])    { delete body_anims[j][i];    body_anims[j][i]    = nullptr; }
            if (body_textures[j][i]) { delete body_textures[j][i]; body_textures[j][i] = nullptr; }
        }
    }
}


// Map weapon slot index to category directory name

static const char* weapon_to_category(int weapon)
{
    switch (weapon)
    {
        case W_GUN:   return "gun";
        case W_HMG:   return "hmg";
        case W_ROCKET:return "gun";    // no separate rocket sheets — reuse gun
        case W_FLAME: return "flame";
        case W_LASER: return "gun";    // reuse gun
        default:      return "gun";
    }
}


// Internal loader: load one PNG and build its Animation

static void load_single(const char* char_name,  const char* category,int   state, Texture**   tex_arr,  Animation** anim_arr)
{
    const char* filename = state_to_name(state);
    if (!filename) return;

    // Build path without sprintf
    char path[256];
    int  pos = 0;
    str_append(path, pos, "resources/animation/all_players/");
    str_append(path, pos, char_name);
    path[pos++] = '/';
    str_append(path, pos, category);
    path[pos++] = '/';
    str_append(path, pos, filename);
    str_append(path, pos, ".png");
    path[pos] = '\0';

    // Look up hardcoded frame data
    const FrameEntry* entry = find_entry(char_name, category, state);

    Texture* tex = new Texture();
    if (!tex->loadFromFile(path))
    {
        delete tex;
        return;
    }
    tex_arr[state] = tex;

    int fw, fh, fc;
    float dur;
    bool  loops;

    if (entry)
    {
        // Pixel-perfect hardcoded values
        fw  = entry->frame_w;
        fh  = entry->frame_h;
        fc  = entry->frame_count;
        dur  = entry->duration;
        loops = entry->loops;
    }
    else
    {
        // Fallback heuristic (new/unmapped sheets)
        int total_w = (int)tex->getSize().x;
        int total_h = (int)tex->getSize().y;
        fc = (total_h > 0) ? (total_w / total_h) : 1;
        if (fc < 1) fc = 1;
        fw  = total_w / fc;
        fh  = total_h;
        dur  = 0.10f;
        loops = true;
    }

    Animation* anim = new Animation();
    anim->setup_single_row(fc, dur, fw, fh, 0, 0);
    anim->set_looping(loops);
    anim_arr[state] = anim;
}


// Load all states for a given category into arrays

void PlayerAnimationSet::load_category(const char* char_name,  const char* category,  Animation** anim_array, Texture**   tex_array)
{
    for (int state = 0; state < P_MAX_STATES; ++state)
    {
        load_single(char_name, category, state, tex_array, anim_array);
    }
}


// Public entry: load all categories for a character

void PlayerAnimationSet::load_character(const char* name)
{
    // Manual copy — no strncpy
    int i = 0;
    for (; i < 31 && name[i]; ++i)
        character_name[i] = name[i];
    character_name[i] = '\0';

    // leg animations (shared across all weapons)
    load_category(name, "leg",   leg_anims,           leg_textures);

    // body animations per weapon slot
    load_category(name, weapon_to_category(W_GUN),  body_anims[W_GUN],   body_textures[W_GUN]);
    load_category(name, weapon_to_category(W_HMG),  body_anims[W_HMG],   body_textures[W_HMG]);
    load_category(name, weapon_to_category(W_FLAME), body_anims[W_FLAME], body_textures[W_FLAME]);
    // ROCKET and LASER reuse gun sheets — share pointers (do NOT double-delete)
    for (int s = 0; s < P_MAX_STATES; ++s)
    {
        body_anims[W_ROCKET][s] = body_anims[W_GUN][s];
        body_textures[W_ROCKET][s] = body_textures[W_GUN][s];
        body_anims[W_LASER][s]  = body_anims[W_GUN][s];
        body_textures[W_LASER][s]  = body_textures[W_GUN][s];
    }
}

void PlayerAnimationSet::update_leg(int state, float dt, Sprite& sprite)
{
    if (state < 0 || state >= P_MAX_STATES) return;
    if (!leg_anims[state]) return;

    // Check if texture needs update
    if (leg_textures[state])
    {
        if (sprite.getTexture() != leg_textures[state])
        {
            sprite.setTexture(*leg_textures[state], true);
            leg_anims[state]->reset();
            leg_anims[state]->play();
        }
    }

    leg_anims[state]->update(dt);
    leg_anims[state]->apply_to_sprite(sprite);
}

void PlayerAnimationSet::update_body(int weapon, int state, float dt, Sprite& sprite)
{
    if (weapon < 0 || weapon >= W_MAX_TYPES) return;
    if (state < 0 || state >= P_MAX_STATES) return;
    if (!body_anims[weapon][state]) return;

    // Check if texture needs update
    if (body_textures[weapon][state])
    {
        if (sprite.getTexture() != body_textures[weapon][state])
        {
            sprite.setTexture(*body_textures[weapon][state], true);
            body_anims[weapon][state]->reset();
            body_anims[weapon][state]->play();
        }
    }

    body_anims[weapon][state]->update(dt);
    body_anims[weapon][state]->apply_to_sprite(sprite);
}

bool PlayerAnimationSet::is_body_finished(int weapon, int state) const
{
    if (weapon < 0 || weapon >= W_MAX_TYPES) return true;
    if (state < 0 || state >= P_MAX_STATES) return true;
    if (!body_anims[weapon][state]) return true;
    return body_anims[weapon][state]->is_finished();
}

// PlayerAnimator
PlayerAnimator::PlayerAnimator(): current_set(nullptr), current_leg_state(P_IDLE), current_body_state(P_IDLE), current_weapon_type(W_GUN), is_facing_right(true), leg_ox(0.0f), leg_oy(0.0f), body_ox(0.0f), body_oy(0.0f)
{
}

PlayerAnimator::~PlayerAnimator()
{
}

void PlayerAnimator::set_character(PlayerAnimationSet* set)
{
    current_set = set;
    // Reset states so textures are applied fresh
    current_leg_state  = -1;
    current_body_state = -1;
}

void PlayerAnimator::set_weapon(int type)
{
    if (type >= 0 && type < W_MAX_TYPES)
        current_weapon_type = type;
}

void PlayerAnimator::set_facing(bool right)
{
    is_facing_right = right;
}

void PlayerAnimator::update_state(int leg_s, int body_s, float delta_time)
{
    if (!current_set) return;

    // Advance animation timers and sync textures through encapsulated interface
    current_set->update_leg(leg_s, delta_time, leg_sprite);
    current_set->update_body(current_weapon_type, body_s, delta_time, body_sprite);

    current_leg_state = leg_s;
    current_body_state = body_s;

    // ---------- Scale & origin (feet-anchored) ----------
    float scale = 2.5f;
    float sign  = is_facing_right ? 1.0f : -1.0f;

    leg_sprite.setScale(scale * sign, scale);
    body_sprite.setScale(scale * sign, scale);

    // Anchor legs at feet
    leg_ox = leg_sprite.getLocalBounds().width  / 2.0f;
    leg_oy = leg_sprite.getLocalBounds().height;
    // Anchor body just above leg attachment point
    body_ox = body_sprite.getLocalBounds().width  / 2.0f;
    body_oy = body_sprite.getLocalBounds().height - 2.0f;
}

void PlayerAnimator::draw(RenderWindow& window, float x, float y)
{
    // Body is drawn first (behind), then legs on top
    float sign = is_facing_right ? 1.0f : -1.0f;
    body_sprite.setPosition(x - body_ox * 2.5f * sign, (y - (14.0f * 2.5f)) - body_oy * 2.5f);
    leg_sprite.setPosition(x - leg_ox * 2.5f * sign, y - leg_oy * 2.5f);

    window.draw(body_sprite);
    window.draw(leg_sprite);
}

bool PlayerAnimator::is_body_finished() const
{
    if (current_set)
    {
        return current_set->is_body_finished(current_weapon_type, current_body_state);
    }
    return true;
}

void PlayerAnimator::reset_body()
{
    // Force body state re-evaluation on next update_state() call
    current_body_state = -1;
}

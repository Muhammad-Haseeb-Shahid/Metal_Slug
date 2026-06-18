#pragma once

#include <SFML/Audio.hpp>

using namespace sf;

class AudioManager
{
private:
    // pointer to currently playing music
    Music* current_music;

    // flag to track if music is actively playing
    bool is_playing;

    // default volume level for all tracks
    float default_volume;

    //  sound buffer and sound object for playing short effects
    SoundBuffer sfx_buffer;
    Sound sfx_sound;

public:
    // constructor initializes all members to safe defaults
    AudioManager();

    // destructor cleans up any allocated music
    ~AudioManager();

    // loads a music file and starts playback immediately
    void play_music(const char* file_path);

    //  loads and plays a short sound effect
    void play_sfx(const char* file_path);

    // stops current music and frees the resource
    void stop_music();

    // changes volume of currently playing track
    void set_music_volume(float volume);

    // enables or disables looping for current track
    void set_music_loop(bool loop);

    // pauses playback without losing position
    void pause_music();

    // resumes from paused state
    void resume_music();

    // returns true if music is currently playing
    bool is_music_playing() const;
};
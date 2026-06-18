#include "../../include/audio/AudioManager.h"

AudioManager::AudioManager()
{
    // start with no music loaded to avoid dangling pointer
    current_music = nullptr;

    // music starts stopped until play_music is called
    is_playing = false;

    // default volume is max; can be lowered per track later
    default_volume = 100.0f;
}

AudioManager::~AudioManager()
{
    // stop and clean up if music was allocated
    if (current_music != nullptr)
    {
        current_music->stop();
        delete current_music;
        current_music = nullptr;
    }
}

void AudioManager::play_music(const char* file_path)
{
    // stop and delete any currently playing track first
    if (current_music != nullptr)
    {
        current_music->stop();
        delete current_music;
        current_music = nullptr;
    }

    // allocate new music object on heap
    current_music = new Music();

    // attempt to load file; skip if it fails
    if (current_music->openFromFile(file_path))
    {
        // apply default settings before playing
        current_music->setVolume(default_volume);
        current_music->setLoop(true);
        current_music->play();
        is_playing = true;
    }
}

void AudioManager::play_sfx(const char* file_path)
{
    //  load sound buffer from file
    if (sfx_buffer.loadFromFile(file_path))
    {
        //  link buffer to sound object and play
        sfx_sound.setBuffer(sfx_buffer);
        sfx_sound.setVolume(default_volume);
        sfx_sound.play();
    }
}

void AudioManager::stop_music()
{
    // only act if music is actually loaded and playing
    if (current_music != nullptr && is_playing)
    {
        current_music->stop();
        is_playing = false;
    }
}

void AudioManager::set_music_volume(float volume)
{
    // clamp volume to valid sfml range before applying
    if (volume < 0.0f) volume = 0.0f;
    if (volume > 100.0f) volume = 100.0f;

    // store for future tracks and apply to current if playing
    default_volume = volume;
    if (current_music != nullptr && is_playing)
    {
        current_music->setVolume(volume);
    }
}

void AudioManager::set_music_loop(bool loop)
{
    // only change setting if music is loaded
    if (current_music != nullptr)
    {
        current_music->setLoop(loop);
    }
}

void AudioManager::pause_music()
{
    // pause only if actually playing
    if (current_music != nullptr && is_playing)
    {
        current_music->pause();
        is_playing = false;
    }
}

void AudioManager::resume_music()
{
    // resume only if paused and music exists
    if (current_music != nullptr && !is_playing)
    {
        current_music->play();
        is_playing = true;
    }
}

bool AudioManager::is_music_playing() const
{
    // return current playback state
    return is_playing;
}
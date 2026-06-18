#include "../../include/render/IntroScreen.h"
#include "../../include/core/Config.h"

IntroScreen::IntroScreen()
{
    //  array of textures initialized to null
    textures = nullptr;

    //  start at first frame index
    current_frame = 0;

    //  reset timer
    frame_timer = 0.0f;

    //  default duration
    frame_duration = 0.1f;

    //  no frames yet
    frame_count = 0;

    //  animation has not finished
    finished = false;

    //  default delay is zero
    start_delay = 0.0f;

    //  zero until load() supplies sizes
    frame_width = 0;
    frame_height = 0;
}

IntroScreen::~IntroScreen()
{
    //  clean up all allocated textures
    if (textures != nullptr)
    {
        for (int i = 0; i < frame_count; ++i)
        {
            if (textures[i] != nullptr)
            {
                delete textures[i];
            }
        }
        delete[] textures;
        textures = nullptr;
    }
}

bool IntroScreen::load(const char* file_path, int fw, int fh, float fps)
{
    //  store frame dimensions
    frame_width  = fw;
    frame_height = fh;
    frame_duration = (fps > 0.0f) ? (1.0f / fps) : 0.1f;

    //  load the large sprite sheet into an Image (RAM) to avoid GPU size limits
    Image full_sheet;
    if (!full_sheet.loadFromFile(file_path))
    {
        return false;
    }

    //  calculate frame count from image width
    unsigned int sheet_w = full_sheet.getSize().x;
    frame_count = (int)(sheet_w / (unsigned int)fw);
    if (frame_count < 1) frame_count = 1;

    //  allocate array for textures
    textures = new Texture*[frame_count];

    //  extract each frame from the image into its own texture
    for (int i = 0; i < frame_count; ++i)
    {
        textures[i] = new Texture();
        //  load only the portion belonging to this frame
        IntRect area(i * fw, 0, fw, fh);
        if (!textures[i]->loadFromImage(full_sheet, area))
        {
            //  clean up and fail if a frame fails to load
            return false; 
        }
        //  optional: smooth textures for better look on large screens
        textures[i]->setSmooth(true);
    }

    //  set the first frame to the sprite
    frame_sprite.setTexture(*textures[0]);

    //  scale sprite so it fills the full screen exactly
    float scale_x = (float)SCREEN_X / (float)fw;
    float scale_y = (float)SCREEN_Y / (float)fh;
    frame_sprite.setScale(scale_x, scale_y);
    frame_sprite.setPosition(0.0f, 0.0f);

    return true;
}

void IntroScreen::update(float delta_time)
{
    //  handle initial start delay
    if (start_delay > 0.0f)
    {
        start_delay -= delta_time;
        return;
    }

    //  stop if no textures or already finished
    if (textures == nullptr || finished) return;

    //  accumulate time
    frame_timer += delta_time;

    //  check if we need to advance to next frame
    if (frame_timer >= frame_duration)
    {
        frame_timer = 0.0f;
        current_frame++;

        //  if we reached the end, mark as finished
        if (current_frame >= frame_count)
        {
            current_frame = frame_count - 1;
            finished = true;
        }
        else
        {
            //  update the sprite with the next frame's texture
            frame_sprite.setTexture(*textures[current_frame]);
        }
    }
}

void IntroScreen::draw(RenderWindow& window)
{
    //  only draw if loaded
    if (textures == nullptr) return;

    //  render using default view
    window.setView(window.getDefaultView());
    window.draw(frame_sprite);
}

bool IntroScreen::is_finished() const
{
    //  return the finished flag so game loop knows when to switch state
    return finished;
}

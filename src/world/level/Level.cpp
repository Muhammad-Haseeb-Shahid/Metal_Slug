#include "../../include/world/level/Level.h"
#include "../../include/world/noise/FractalNoise.h"
#include "../../include/world/noise/NoiseProfile.h"
#include <cmath>
using namespace std;

Level::Level() : grid(nullptr), blocks(nullptr), width(0), height(0), block_count(0), biomes(nullptr), biome_count(0), cell_size(0), wall_texture_ptr(nullptr), top_texture_ptr(nullptr), bridge_texture_ptr(nullptr), bridge_tilted_texture_ptr(nullptr), water_texture_ptr(nullptr), deep_texture_ptr(nullptr), noise_engine(nullptr), profile_ptr(nullptr) {} // default constructor initializes all pointers to null and sizes to zero

Level::Level(int h, int w, int c_size)
{
    height = h; // assigns level height in blocks
    width = w; // assigns level width in blocks
    cell_size = c_size; // sets pixel dimension of each block
    blocks = nullptr; 
    biomes = nullptr; 
    biome_count = 0; // resets biome counter
    block_count = 0; // resets block counter
    wall_texture_ptr = nullptr; 
    top_texture_ptr = nullptr;
    bridge_texture_ptr = nullptr; 
    bridge_tilted_texture_ptr = nullptr; 
    water_texture_ptr = nullptr; 
    deep_texture_ptr = nullptr; 
    noise_engine = nullptr; 
    profile_ptr = nullptr; 
    initialize_grid(); // allocates legacy character grid
}

void Level::cleanup()
{
    if (grid != nullptr) // checks if legacy grid exists
    {
        for (int i = 0; i < height; ++i) // iterates through grid rows
        {
            delete[] grid[i]; // frees current grid row
        }
        delete[] grid; // frees grid row pointers
        grid = nullptr; // resets pointer to prevent dangling reference
    }

    if (blocks != nullptr) // checks if modern block grid exists
    {
        for (int i = 0; i < height; ++i) // iterates through block rows
        {
            delete[] blocks[i]; // frees current block row
        }
        delete[] blocks; // frees block row pointers
        blocks = nullptr; // resets pointer to prevent dangling reference
    }

    if (biomes != nullptr) // checks if biome array exists
    {
        delete[] biomes; // frees opaque biome array
        biomes = nullptr; // resets pointer to prevent dangling reference
    }
}

Level::~Level()
{
    cleanup(); // frees all dynamically allocated grids

    if (wall_texture_ptr != nullptr) delete wall_texture_ptr; // frees wall texture memory
    if (top_texture_ptr != nullptr) delete top_texture_ptr; // frees top texture memory
    if (bridge_texture_ptr != nullptr) delete bridge_texture_ptr; // frees bridge texture memory
    if (bridge_tilted_texture_ptr != nullptr) delete bridge_tilted_texture_ptr; // frees tilted bridge texture memory
    if (water_texture_ptr != nullptr) delete water_texture_ptr; // frees water texture memory
    if (deep_texture_ptr != nullptr) delete deep_texture_ptr; // frees deep water texture memory
}

void Level::take_data_from(Level* other)
{
    if (other == nullptr) return; // exits early if source is null

    cleanup(); // clears existing memory before transfer

    this->grid = other->grid; // transfers legacy grid ownership
    this->blocks = other->blocks; // transfers modern block grid ownership
    this->width = other->width; // copies width dimension
    this->height = other->height; // copies height dimension
    this->biomes = other->biomes; // transfers biome array ownership
    this->biome_count = other->biome_count; // copies biome count
    this->block_count = other->block_count; // copies block count

    other->grid = nullptr; // nullifies source grid pointer
    other->blocks = nullptr; // nullifies source block pointer
    other->biomes = nullptr; // nullifies source biome pointer
}

void Level::set_noise_context(FractalNoise* n, NoiseProfile* p)
{
    this->noise_engine = n; // assigns external noise engine
    this->profile_ptr = p; // assigns external noise profile
}

void Level::check_and_expand(float player_x)
{
    if (noise_engine == nullptr || profile_ptr == nullptr) return; // prevents expansion if noise context is missing

    float trigger_edge = (float)(width * cell_size) - 2000.0f; // calculates threshold for loading next chunk
    if (player_x < trigger_edge) return; // skips expansion if player is far from edge

    int expansion_amount = 500; // sets fixed chunk size for expansion
    int new_width = width + expansion_amount; // calculates new total map width

    char** new_grid = new char* [height]; // allocates expanded legacy grid
    Block** new_blocks = new Block* [height]; // allocates expanded modern grid

    for (int i = 0; i < height; ++i) // iterates through each row
    {
        new_grid[i] = new char[new_width]; // allocates new expanded row
        new_blocks[i] = new Block[new_width]; // allocates new expanded block row

        for (int j = 0; j < width; ++j) // iterates through existing columns
        {
            new_grid[i][j] = grid[i][j]; // copies existing legacy tile
            new_blocks[i][j] = blocks[i][j]; // copies existing modern block
        }

        for (int j = width; j < new_width; ++j) // iterates through new empty columns
        {
            new_grid[i][j] = '\0'; // initializes legacy cell to empty
            new_blocks[i][j].type = 0; // initializes block to air
            new_blocks[i][j].x = j; // assigns block x coordinate
            new_blocks[i][j].y = i; // assigns block y coordinate
            new_blocks[i][j].is_water = false; // clears water flag
        }
    }

    float noise_scale = profile_ptr->get_scale() / 2.5f; // fetches and tightens noise scale
    float sea_level_y = (float)height * profile_ptr->get_sea_level(); // calculates absolute sea level row

    for (int x = width; x < new_width; ++x) // iterates across newly added columns
    {
        float noise_val = noise_engine->sample((float)x / noise_scale, 0.0f, 0.0f); // fetches terrain noise value
        float base_ground = (float)height * 0.6f; // sets default plains elevation
        float variation = 0.65f * (float)height; // sets default elevation variation
        
        int ground_i = (int)(base_ground + (noise_val - 0.5f) * variation); // calculates procedural ground index
        
        int prev_y = -1; // initializes previous surface tracker
        if (x > 0) { // ensures previous column exists
            for(int y = 0; y < height; ++y) { // scans previous column top down
                if(new_blocks[y][x-1].type == 1) { // checks for surface block
                    prev_y = y; // stores surface row
                    break; // exits scan early
                }
            }
        }
        
        if (prev_y != -1) { // applies reachability constraints if previous surface found
            if (ground_i > prev_y + 2) ground_i = prev_y + 2; // limits maximum drop
            if (ground_i < prev_y - 2) ground_i = prev_y - 2; // limits maximum climb
        }

        if (ground_i < 2) ground_i = 2; // clamps terrain to prevent skybox clipping
        if (ground_i >= height) ground_i = height - 1; // clamps terrain to prevent bedrock clipping

        for (int y = 0; y < height; ++y) // iterates vertically through column
        {
            int b_type = 0; // defaults new block to air
            if (y >= ground_i) b_type = (y == ground_i) ? 1 : 2; // assigns surface or underground type based on depth

            new_blocks[y][x].type = b_type; // applies calculated block type
            new_blocks[y][x].is_water = (y >= (int)sea_level_y); // flags block if below sea level
            
            if (new_blocks[y][x].is_water) new_grid[y][x] = 'w'; // updates legacy grid with water char
            else if (b_type != 0) new_grid[y][x] = 'g'; // updates legacy grid with ground char
        }
    }

    int old_height = height; // stores previous height for cleanup
    char** old_grid = grid; // stores previous grid pointer for cleanup
    Block** old_blocks = blocks; // stores previous block pointer for cleanup

    this->grid = new_grid; // assigns newly generated legacy grid
    this->blocks = new_blocks; // assigns newly generated modern grid
    this->width = new_width; // updates internal width state

    for (int i = 0; i < old_height; ++i) // iterates through old rows
    {
        delete[] old_grid[i]; // frees old legacy row
        delete[] old_blocks[i]; // frees old modern row
    }
    delete[] old_grid; // frees old legacy array
    delete[] old_blocks; // frees old modern array
}

void Level::initialize_grid()
{
    grid = new char* [height]; // allocates legacy grid row pointers
    for (int i = 0; i < height; ++i) // iterates through rows
    {
        grid[i] = new char[width]; // allocates legacy grid columns
        for (int j = 0; j < width; ++j) // iterates through columns
        {
            grid[i][j] = '\0'; // initializes cell to empty
        }
    }
}

void Level::set_block(int row, int col, char block_type)
{
    if (row >= 0 && row < height && col >= 0 && col < width) // verifies coordinates are within bounds
    {
        grid[row][col] = block_type; // assigns character to legacy grid
    }
}

void Level::load_block_texture(const char* file_path)
{
    wall_texture_ptr = new Texture(); // allocates texture object
    wall_texture_ptr->loadFromFile(file_path); // loads pixel data from disk
    wall_sprite.setTexture(*wall_texture_ptr); // binds texture to sprite
}

void Level::load_top_block_texture(const char* file_path)
{
    top_texture_ptr = new Texture(); // allocates texture object
    top_texture_ptr->loadFromFile(file_path); // loads pixel data from disk
    top_sprite.setTexture(*top_texture_ptr); // binds texture to sprite
}

void Level::load_bridge_block_texture(const char* file_path)
{
    bridge_texture_ptr = new Texture(); // allocates texture object
    bridge_texture_ptr->loadFromFile(file_path); // loads pixel data from disk
    bridge_sprite.setTexture(*bridge_texture_ptr); // binds texture to sprite
}

void Level::load_bridge_tilted_texture(const char* file_path)
{
    bridge_tilted_texture_ptr = new Texture(); // allocates texture object
    bridge_tilted_texture_ptr->loadFromFile(file_path); // loads pixel data from disk
    bridge_tilted_sprite.setTexture(*bridge_tilted_texture_ptr); // binds texture to sprite
}

void Level::load_water_texture(const char* file_path)
{
    water_texture_ptr = new Texture(); // allocates texture object
    water_texture_ptr->loadFromFile(file_path); // loads pixel data from disk
    water_sprite.setTexture(*water_texture_ptr); // binds texture to sprite
    water_sprite.setColor(Color(255, 255, 255, 160)); // sets semi-transparent alpha for water overlay
}

void Level::load_deep_block_texture(const char* file_path)
{
    deep_texture_ptr = new Texture(); // allocates texture object
    deep_texture_ptr->loadFromFile(file_path); // loads pixel data from disk
    deep_sprite.setTexture(*deep_texture_ptr); // binds texture to sprite
}

void Level::draw(RenderWindow& window, View& camera_view)
{
    draw_solids(window, camera_view); // renders terrain blocks
    draw_water(window, camera_view); // renders water blocks
}

void Level::draw_solids(RenderWindow& window, View& camera_view)
{
    float view_center_x = camera_view.getCenter().x; // gets camera center x
    float view_center_y = camera_view.getCenter().y; // gets camera center y
    float view_size_x = camera_view.getSize().x; // gets camera width
    float view_size_y = camera_view.getSize().y; // gets camera height
    
    float view_top_left_x = view_center_x - view_size_x / 2.0f; // calculates left camera bound
    float view_top_left_y = view_center_y - view_size_y / 2.0f; // calculates top camera bound
    float view_bottom_right_x = view_top_left_x + view_size_x; // calculates right camera bound
    float view_bottom_right_y = view_top_left_y + view_size_y; // calculates bottom camera bound

    int start_col = (int)(view_top_left_x / cell_size); // calculates starting column for render loop
    int end_col = (int)(view_bottom_right_x / cell_size) + 1; // calculates ending column for render loop
    int start_row = (int)(view_top_left_y / cell_size); // calculates starting row for render loop
    int end_row = (int)(view_bottom_right_y / cell_size) + 1; // calculates ending row for render loop

    if (start_col < 0) start_col = 0; // clamps left boundary to map
    if (end_col >= width) end_col = width - 1; // clamps right boundary to map
    if (start_row < 0) start_row = 0; // clamps top boundary to map
    if (end_row >= height) end_row = height - 1; // clamps bottom boundary to map

    for (int i = start_row; i <= end_row; ++i) // iterates visible rows
    {
        for (int j = start_col; j <= end_col; ++j) // iterates visible columns
        {
            bool is_solid = false; // assumes block is empty initially
            if (grid != nullptr && grid[i][j] == 'g') is_solid = true; // checks legacy grid for solid status
            if (blocks != nullptr && blocks[i] != nullptr && blocks[i][j].type != 0) is_solid = true; // checks modern grid for solid status

            if (is_solid) // proceeds if block has geometry
            {
                bool is_bridge = false; // assumes block is standard terrain
                if (grid != nullptr && grid[i][j] != '\0' && grid[i][j] != 'w') // checks legacy grid for non-air and non-water
                {
                    if (blocks == nullptr || blocks[i] == nullptr || blocks[i][j].type == 0) // verifies lack of modern block equivalent
                    {
                        is_bridge = true; // infers legacy bridge piece
                    }
                }
                
                if (blocks != nullptr && blocks[i] != nullptr && blocks[i][j].type == 4) // checks modern grid for explicit bridge type
                {
                    is_bridge = true; // confirms explicit bridge piece
                }

                if (is_bridge && bridge_texture_ptr != nullptr) // processes bridge rendering
                {
                    bool is_s_right = false; // tracks if bridge slants right
                    bool is_s_left = false; // tracks if bridge slants left
                    if (blocks != nullptr && blocks[i] != nullptr) // safely checks modern grid
                    {
                        is_s_right = blocks[i][j].is_slant_right; // extracts right slant status
                        is_s_left = blocks[i][j].is_slant_left; // extracts left slant status
                    }

                    if ((is_s_right || is_s_left) && bridge_tilted_texture_ptr != nullptr) // processes sloped bridges
                    {
                        bridge_tilted_sprite.setPosition((float)(j * cell_size), (float)(i * cell_size)); // anchors sprite position
                        float scale_x = (float)cell_size / bridge_tilted_texture_ptr->getSize().x; // calculates horizontal scale
                        float scale_y = (float)cell_size / bridge_tilted_texture_ptr->getSize().y; // calculates vertical scale
                        
                        if (is_s_right) // processes right-slant variation
                        {
                            bridge_tilted_sprite.setScale(-scale_x, scale_y); // horizontally flips texture
                            bridge_tilted_sprite.setPosition((float)(j * cell_size + cell_size), (float)(i * cell_size)); // adjusts anchor for flip offset
                        }
                        else // processes left-slant variation
                        {
                            bridge_tilted_sprite.setScale(scale_x, scale_y); // applies normal scaling
                        }
                        
                        window.draw(bridge_tilted_sprite); // draws sloped bridge
                    }
                    else // processes flat bridges
                    {
                        bridge_sprite.setPosition((float)(j * cell_size), (float)(i * cell_size)); // anchors sprite position
                        float scale_x = (float)cell_size / bridge_texture_ptr->getSize().x; // calculates horizontal scale
                        float scale_y = (float)cell_size / bridge_texture_ptr->getSize().y; // calculates vertical scale
                        bridge_sprite.setScale(scale_x, scale_y); // applies standard scaling
                        window.draw(bridge_sprite); // draws flat bridge
                    }
                }
                else // processes standard terrain blocks
                {
                    bool is_top = true; // assumes block is surface level
                    bool is_submerged = false; // assumes block is dry
                    if (i > 0) // checks if block is not at map ceiling
                    {
                        bool above_solid = false; // tracks if block immediately above is solid
                        if (grid != nullptr && grid[i - 1][j] != '\0' && grid[i - 1][j] != 'w') above_solid = true; // checks legacy grid above
                        if (blocks != nullptr && blocks[i - 1] != nullptr && blocks[i - 1][j].type != 0) above_solid = true; // checks modern grid above
                        
                        if (above_solid) is_top = false; // revokes surface status if covered

                        if (grid != nullptr && grid[i - 1][j] == 'w') is_submerged = true; // checks legacy grid for water above
                        if (blocks != nullptr && blocks[i - 1] != nullptr && blocks[i - 1][j].is_water) is_submerged = true; // checks modern grid for water above
                    }

                    if (is_top) // processes surface level blocks
                    {
                        if (is_submerged && deep_texture_ptr != nullptr) // processes underwater surface blocks
                        {
                            deep_sprite.setPosition((float)(j * cell_size), (float)(i * cell_size)); // anchors deep texture
                            float scale_x = (float)cell_size / deep_texture_ptr->getSize().x; // calculates horizontal scale
                            float scale_y = (float)cell_size / deep_texture_ptr->getSize().y; // calculates vertical scale
                            deep_sprite.setScale(scale_x, scale_y); // applies uniform scaling
                            window.draw(deep_sprite); // draws deep underwater surface
                        }
                        else if (top_texture_ptr != nullptr) // processes dry surface blocks
                        {
                            top_sprite.setPosition((float)(j * cell_size), (float)(i * cell_size)); // anchors top texture
                            float scale_x = (float)cell_size / top_texture_ptr->getSize().x; // calculates horizontal scale
                            float scale_y = (float)cell_size / top_texture_ptr->getSize().y; // calculates vertical scale
                            top_sprite.setScale(scale_x, scale_y); // applies uniform scaling
                            window.draw(top_sprite); // draws dry grass surface
                        }
                    }
                    else if (wall_texture_ptr != nullptr) // processes underground blocks
                    {
                        wall_sprite.setPosition((float)(j * cell_size), (float)(i * cell_size)); // anchors wall texture
                        float scale_x = (float)cell_size / wall_texture_ptr->getSize().x; // calculates horizontal scale
                        float scale_y = (float)cell_size / wall_texture_ptr->getSize().y; // calculates vertical scale
                        wall_sprite.setScale(scale_x, scale_y); // applies uniform scaling
                        window.draw(wall_sprite); // draws underground dirt
                    }
                }
            }
        }
    }
}

void Level::draw_water(RenderWindow& window, View& camera_view)
{
    if (water_texture_ptr == nullptr) return; // aborts if water graphics missing

    float view_center_x = camera_view.getCenter().x; // gets camera center x
    float view_center_y = camera_view.getCenter().y; // gets camera center y
    float view_size_x = camera_view.getSize().x; // gets camera width
    float view_size_y = camera_view.getSize().y; // gets camera height
    
    float view_top_left_x = view_center_x - view_size_x / 2.0f; // calculates left camera bound
    float view_top_left_y = view_center_y - view_size_y / 2.0f; // calculates top camera bound
    float view_bottom_right_x = view_top_left_x + view_size_x; // calculates right camera bound
    float view_bottom_right_y = view_top_left_y + view_size_y; // calculates bottom camera bound

    int start_col = (int)(view_top_left_x / cell_size); // calculates starting column for render loop
    int end_col = (int)(view_bottom_right_x / cell_size) + 1; // calculates ending column for render loop
    int start_row = (int)(view_top_left_y / cell_size); // calculates starting row for render loop
    int end_row = (int)(view_bottom_right_y / cell_size) + 1; // calculates ending row for render loop

    if (start_col < 0) start_col = 0; // clamps left boundary to map
    if (end_col >= width) end_col = width - 1; // clamps right boundary to map
    if (start_row < 0) start_row = 0; // clamps top boundary to map
    if (end_row >= height) end_row = height - 1; // clamps bottom boundary to map

    for (int i = start_row; i <= end_row; ++i) // iterates visible rows
    {
        for (int j = start_col; j <= end_col; ++j) // iterates visible columns
        {
            bool has_water = false; // assumes block is dry initially
            if (grid != nullptr && grid[i][j] == 'w') has_water = true; // checks legacy grid for water status
            if (blocks != nullptr && blocks[i] != nullptr && blocks[i][j].is_water) has_water = true; // checks modern grid for water status

            if (has_water) // processes water rendering
            {
                water_sprite.setPosition((float)(j * cell_size), (float)(i * cell_size)); // anchors water sprite
                float scale_x = (float)cell_size / water_texture_ptr->getSize().x; // calculates horizontal scale
                float scale_y = (float)cell_size / water_texture_ptr->getSize().y; // calculates vertical scale
                water_sprite.setScale(scale_x, scale_y); // applies uniform scaling
                window.draw(water_sprite); // draws transparent water overlay
            }
        }
    }
}

char Level::get_block(int row, int col) const
{
    if (row >= 0 && row < height && col >= 0 && col < width) // verifies coordinates are within bounds
    {
        if (grid != nullptr) return grid[row][col]; // returns legacy character type
    }
    return '\0'; // returns empty character if out of bounds
}

bool Level::is_solid_at_pixel(float x, float y) const
{
    int col = (int)(x / cell_size); // calculates column index from x coordinate
    int row = (int)(y / cell_size); // calculates row index from y coordinate

    if (col >= 0 && col < width && row >= 0 && row < height) // checks if calculated indices are within map bounds
    {
        if (blocks != nullptr && blocks[row] != nullptr) // checks modern procedural grid existence
        {
            if (blocks[row][col].type != 0) return true; // confirms solid modern block presence
        }
        
        if (grid != nullptr) return grid[row][col] != '\0' && grid[row][col] != 'w'; // confirms solid legacy block presence
    }
    return false; // defaults to empty air if out of bounds
}

bool Level::is_water_at_pixel(float x, float y) const
{
    int col = (int)(x / cell_size); // calculates column index from x coordinate
    int row = (int)(y / cell_size); // calculates row index from y coordinate

    if (col >= 0 && col < width && row >= 0 && row < height) // checks if calculated indices are within map bounds
    {
        if (blocks != nullptr && blocks[row] != nullptr) // checks modern procedural grid existence
        {
            if (blocks[row][col].is_water) return true; // confirms water status from modern block
        }
        if (grid != nullptr) return grid[row][col] == 'w'; // confirms water status from legacy character
    }
    return false; // defaults to dry air if out of bounds
}

int Level::get_cell_size() const
{
    return cell_size; // returns configured pixel dimension
}

bool Level::is_slant_at_pixel(float x, float y, bool& is_right) const
{
    int col = (int)(x / (float)cell_size); // converts pixel x to column index
    int feetRow = (int)(y / (float)cell_size); // converts pixel y to row index

    if (col < 0 || col >= width) return false; // prevents out of bounds access

    for (int row = feetRow; row >= feetRow - 1; row--) // checks current row and row above for slopes
    {
        if (row >= 0 && row < height && blocks != nullptr && blocks[row] != nullptr) // verifies row validity
        {
            if (blocks[row][col].is_slant_right) // checks for right slope
            {
                is_right = true; // sets reference output to true
                return true; // confirms sloped surface presence
            }
            if (blocks[row][col].is_slant_left) // checks for left slope
            {
                is_right = false; // sets reference output to false
                return true; // confirms sloped surface presence
            }
        }
    }
    return false; // confirms lack of sloped surface
}

float Level::get_slant_height_at_pixel(float x, float y) const
{
    int col = (int)(x / (float)cell_size); // calculates column index
    int feetRow = (int)(y / (float)cell_size); // calculates row index

    if (col < 0 || col >= width) return y; // defaults to original y if out of bounds

    for (int row = feetRow; row >= feetRow - 1; row--) // iterates through relevant rows
    {
        if (row >= 0 && row < height && blocks != nullptr && blocks[row] != nullptr) // verifies row validity
        {
            float tile_y = (float)(row * cell_size); // calculates top pixel coordinate of tile
            float tile_x = (float)(col * cell_size); // calculates left pixel coordinate of tile
            float local_x = x - tile_x; // calculates relative x coordinate

            if (blocks[row][col].is_slant_right) // handles right slant calculation
            {
                return tile_y + local_x; // returns sloped elevation coordinate
            }
            if (blocks[row][col].is_slant_left) // handles left slant calculation
            {
                return tile_y + ((float)cell_size - local_x); // returns sloped elevation coordinate
            }
        }
    }
    return y; // returns default y if no slope found
}

float Level::get_ground_y(float x) const
{
    int col = (int)(x / cell_size); // calculates grid column from x coordinate
    if (col < 0 || col >= width) return (float)(height * cell_size); // defaults to map bottom if out of bounds

    for (int row = 1; row < height; ++row) // iterates vertically from top to bottom
    {
        if (blocks != nullptr && blocks[row] != nullptr && blocks[row][col].type != 0) // checks for any solid block
        {
            if (blocks[row][col].is_slant_right || blocks[row][col].is_slant_left) // checks if block is dynamic slant
            {
                return get_slant_height_at_pixel(x, (float)(row * cell_size + 1)); // returns specific slant elevation
            }

            if (blocks[row - 1] != nullptr && blocks[row - 1][col].type == 0) // verifies block above is air
            {
                return (float)(row * cell_size); // returns pixel y coordinate of solid surface
            }
        }
    }
    
    for (int row = height - 1; row >= 0; --row) // falls back to bottom up search
    {
        if (blocks != nullptr && blocks[row] != nullptr && blocks[row][col].type != 0) // checks for solid block
            return (float)(row * cell_size); // returns pixel y coordinate
    }

    return (float)(height * cell_size); // defaults to map bottom
}

float Level::get_water_surface_y(float x) const
{
    int col = (int)(x / cell_size); // calculates grid column from x coordinate
    if (col < 0 || col >= width) return (float)(height * cell_size); // defaults to map bottom if out of bounds

    for (int row = 0; row < height; ++row) // iterates vertically from top to bottom
    {
        if (blocks != nullptr && blocks[row] != nullptr && blocks[row][col].is_water) // checks modern grid for water
        {
            return (float)(row * cell_size); // returns pixel y coordinate of water surface
        }
        if (grid != nullptr && grid[row][col] == 'w') // checks legacy grid for water
        {
            return (float)(row * cell_size); // returns pixel y coordinate of water surface
        }
    }
    return (float)(height * cell_size); // defaults to map bottom if no water found
}

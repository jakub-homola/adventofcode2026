#include "../helpers/helpers.hpp"



int main()
{
    timer tm;
    tm.start();

    std::vector<std::string> lines = read_lines();

    std::unordered_map<int,std::vector<int>> connections;
    for(std::string & line : lines)
    {
        int x;
        sscanf(line.c_str(), "%d", &x);
        auto it_x = connections.find(x);
        if(it_x == connections.end())
        {
            it_x = connections.insert({x, std::vector<int>()}).first;
        }

        char * str = strchr(line.data(), '-');
        while(str != nullptr)
        {
            str++;

            int y;
            sscanf(str, "%d", &y);

            auto it_y = connections.find(y);
            if(it_y == connections.end())
            {
                it_y = connections.insert({y, std::vector<int>()}).first;
            }

            it_x->second.push_back(y);
            it_y->second.push_back(x);

            str = strchr(str, ',');
        }
    }

    // for(auto & it : connections)
    // {
    //     printf("%d:", it.first);
    //     for(auto & i : it.second) printf(" %d", i);
    //     printf("\n");
    // }

    int grid_size = sqrt(connections.size());

    std::vector<std::vector<int>> grid(grid_size, std::vector<int>(grid_size, -1));

    for(int r = 0; r < grid_size; r++)
    {
        for(int c = 0; c < grid_size; c++)
        {
            int neigh_top = -1;
            int neigh_left = -1;
            if(r > 0) neigh_top = grid[r-1][c];
            if(c > 0) neigh_left = grid[r][c-1];
            int num_neighs = 4;
            if(r == 0 || r == grid_size - 1) num_neighs--;
            if(c == 0 || c == grid_size - 1) num_neighs--;

            auto it = std::find_if(connections.begin(), connections.end(), [&](const auto & p){
                auto neighs = p.second;
                if(neighs.size() != num_neighs) return false;
                if(neigh_top >= 0 && std::find(neighs.begin(), neighs.end(), neigh_top) == neighs.end()) return false;
                if(neigh_left >= 0 && std::find(neighs.begin(), neighs.end(), neigh_left) == neighs.end()) return false;
                return true;
            });
            grid[r][c] = it->first;
            connections.erase(it);
        }
    }

    // for(auto & v : grid)
    // {
    //     for(int x : v) printf(" %4d", x);
    //     printf("\n");
    // }

    int target_lamp_1_r = 47;
    int target_lamp_1_c = 30;
    int target_lamp_2_r = 29;
    int target_lamp_2_c = 59;
    int target_lamp_3_r = 56;
    int target_lamp_3_c = 35;

    int shift_dr = 0;
    int shift_dc = 0;

    int transp_rot_idx = 0;

    while(true)
    {
        int grid_lamp_1_r = -1;
        int grid_lamp_1_c = -1;
        for(int r = 0; r < grid_size; r++)
        {
            for(int c = 0; c < grid_size; c++)
            {
                if(grid[r][c] == 1)
                {
                    grid_lamp_1_r = r;
                    grid_lamp_1_c = c;
                }
            }
        }
        int curr_l1r = target_lamp_1_r - shift_dr;
        int curr_l1c = target_lamp_1_c - shift_dc;
        int curr_l2r = target_lamp_2_r - shift_dr;
        int curr_l2c = target_lamp_2_c - shift_dc;
        int curr_l3r = target_lamp_3_r - shift_dr;
        int curr_l3c = target_lamp_3_c - shift_dc;

        bool lamp_1_bad = (curr_l1r < 0 || curr_l1r >= grid_size || curr_l1c < 0 || curr_l1c >= grid_size || grid[curr_l1r][curr_l1c] != 1);
        bool lamp_2_bad = (curr_l2r < 0 || curr_l2r >= grid_size || curr_l2c < 0 || curr_l2c >= grid_size || grid[curr_l2r][curr_l2c] != 2);
        bool lamp_3_bad = (curr_l3r < 0 || curr_l3r >= grid_size || curr_l3c < 0 || curr_l3c >= grid_size || grid[curr_l3r][curr_l3c] != 3);

        if(lamp_1_bad)
        {
            // shift
            shift_dr = target_lamp_1_r - grid_lamp_1_r;
            shift_dc = target_lamp_1_c - grid_lamp_1_c;
            continue;
        }
        if(lamp_2_bad || lamp_3_bad)
        {
            if(transp_rot_idx % 2 == 0)
            {
                // transpose
                std::vector<std::vector<int>> new_grid(grid_size, std::vector<int>(grid_size, -1));
                for(int r = 0; r < grid_size; r++)
                {
                    for(int c = 0; c < grid_size; c++)
                    {
                        new_grid[r][c] = grid[c][r];
                    }
                }
                grid = new_grid;
            }
            else
            {
                // rotate
                std::vector<std::vector<int>> new_grid(grid_size, std::vector<int>(grid_size, -1));
                for(int r = 0; r < grid_size; r++)
                {
                    for(int c = 0; c < grid_size; c++)
                    {
                        new_grid[r][c] = grid[grid_size - c - 1][r];
                    }
                }
                grid = new_grid;
            }
            transp_rot_idx++;
            continue;
        }

        break;
    }

    int grid_lamp_2026_r = -1;
    int grid_lamp_2026_c = -1;
    for(int r = 0; r < grid_size; r++)
    {
        for(int c = 0; c < grid_size; c++)
        {
            if(grid[r][c] == 2026) { grid_lamp_2026_r = r; grid_lamp_2026_c = c; }
        }
    }
    int pos_2026_r = grid_lamp_2026_r + shift_dr;
    int pos_2026_c = grid_lamp_2026_c + shift_dc;

    printf("%d,%d\n", pos_2026_r, pos_2026_c);



    tm.stop();
    printf("Time: %.3f ms\n", tm.get_time_ms());

    return 0;
}

#include "../helpers/helpers.hpp"



int main()
{
    timer tm;
    tm.start();

    std::vector<std::string> grid_in;
    read_lines(grid_in);
    std::vector<std::string> grid = grid_pad(grid_in, '#');
    int height = grid_in.size();
    int width = grid_in[0].length();

    std::deque<Loc2<int>> candidates;

    for(int r = 1; r <= height; r++)
    {
        for(int c = 1; c <= width; c++)
        {
            candidates.push_back({r,c});
            candidates.push_back({r,c});
            candidates.push_back({r,c});
            candidates.push_back({r,c});
        }
    }

    while(candidates.size() > 0)
    {
        Loc2 candid = candidates.front();
        candidates.pop_front();
        int r = candid.r;
        int c = candid.c;
        if(grid[r][c] != '.') continue;
        bool barrier_top = (grid[r-1][c] == '#' || grid[r-1][c] == 'L' || grid[r-1][c] == 'J' || grid[r-1][c] == '-');
        bool barrier_bot = (grid[r+1][c] == '#' || grid[r+1][c] == 'F' || grid[r+1][c] == '7' || grid[r+1][c] == '-');
        bool barrier_lft = (grid[r][c-1] == '#' || grid[r][c-1] == 'J' || grid[r][c-1] == '7' || grid[r][c-1] == '|');
        bool barrier_rgt = (grid[r][c+1] == '#' || grid[r][c+1] == 'L' || grid[r][c+1] == 'F' || grid[r][c+1] == '|');
        bool trace_top = (grid[r-1][c] == 'F' || grid[r-1][c] == '7' || grid[r-1][c] == '|');
        bool trace_bot = (grid[r+1][c] == 'J' || grid[r+1][c] == 'L' || grid[r+1][c] == '|');
        bool trace_lft = (grid[r][c-1] == 'L' || grid[r][c-1] == 'F' || grid[r][c-1] == '-');
        bool trace_rgt = (grid[r][c+1] == '7' || grid[r][c+1] == 'J' || grid[r][c+1] == '-');

        if(!barrier_top && !barrier_bot &&  barrier_lft &&  barrier_rgt) grid[r][c] = '|';
        if(!barrier_top &&  barrier_bot && !barrier_lft &&  barrier_rgt) grid[r][c] = 'J';
        if(!barrier_top &&  barrier_bot &&  barrier_lft && !barrier_rgt) grid[r][c] = 'L';
        if( barrier_top && !barrier_bot && !barrier_lft &&  barrier_rgt) grid[r][c] = '7';
        if( barrier_top && !barrier_bot &&  barrier_lft && !barrier_rgt) grid[r][c] = 'F';
        if( barrier_top &&  barrier_bot && !barrier_lft && !barrier_rgt) grid[r][c] = '-';

        if(!trace_top && !trace_bot &&  trace_lft &&  trace_rgt) grid[r][c] = '-';
        if(!trace_top &&  trace_bot && !trace_lft &&  trace_rgt) grid[r][c] = 'F';
        if(!trace_top &&  trace_bot &&  trace_lft && !trace_rgt) grid[r][c] = '7';
        if( trace_top && !trace_bot && !trace_lft &&  trace_rgt) grid[r][c] = 'L';
        if( trace_top && !trace_bot &&  trace_lft && !trace_rgt) grid[r][c] = 'J';
        if( trace_top &&  trace_bot && !trace_lft && !trace_rgt) grid[r][c] = '|';

        if(grid[r][c] != '.')
        {
            candidates.push_back({r+1,c});
            candidates.push_back({r-1,c});
            candidates.push_back({r,c-1});
            candidates.push_back({r,c+1});
        }
    }

    // for(int r = 0; r < grid.size(); r++)
    // {
    //     printf("%s\n", grid[r].c_str());
    // }

    std::vector<uint64_t> vals(256, 0);
    vals['.'] = 0;
    vals['#'] = 0;
    vals['|'] = 2;
    vals['-'] = 3;
    vals['F'] = 5;
    vals['7'] = 7;
    vals['L'] = 11;
    vals['J'] = 13;
    uint64_t result = 0;
    for(int rr = 1; rr <= height; rr++)
    {
        for(int cc = 1; cc <= width; cc++)
        {
            int r = rr - 1;
            int c = cc - 1;
            int x = grid[rr][cc];
            result += vals[x] * (1 + r + 1000 * c);
        }
    }

    printf("%ld\n", result);



    tm.stop();
    printf("Time: %.3f ms\n", tm.get_time_ms());

    return 0;
}

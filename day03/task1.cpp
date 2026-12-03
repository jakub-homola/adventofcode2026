#include "../helpers/helpers.hpp"



int main()
{
    timer tm;
    tm.start();



    std::vector<std::vector<char>> grid;
    read_lines(grid);
    int height = grid.size();
    int width = grid[0].size();

    int n_squares = 0;
    for(int r = 0; r < height; r++)
    {
        for(int c = 0; c < width; c++)
        {
            if(grid[r][c] == '#')
            {
                int max_size = std::min(width - c - 1, height - r - 1);
                for(int s = 1; s <= max_size; s++)
                {
                    char tl = grid[r][c];
                    char tr = grid[r][c+s];
                    char bl = grid[r+s][c];
                    char br = grid[r+s][c+s];
                    if(tl == '#' && tr == '#' && bl == '#' && br == '#')
                    {
                        n_squares++;
                    }
                }
            }
        }
    }

    printf("%d\n", n_squares);



    tm.stop();
    printf("Time: %.3f ms\n", tm.get_time_ms());

    return 0;
}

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
                int max_d1 = width - c - 1;
                for(int d1 = 1; d1 <= max_d1; d1++)
                {
                    int max_d2 = std::min(c, height - r - 1 - d1);
                    for(int d2 = 0; d2 <= max_d2; d2++)
                    {
                        char tl = grid[r][c];
                        char tr = grid[r+d2][c+d1];
                        char br = grid[r+d1+d2][c+d1-d2];
                        char bl = grid[r+d1][c-d2];
                        bool is_square = tl == '#' && tr == '#' && bl == '#' && br == '#';
                        if(is_square)
                        {
                            n_squares++;
                        }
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

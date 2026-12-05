#include "../helpers/helpers.hpp"



int main()
{
    timer tm;
    tm.start();

    std::vector<std::vector<char>> lines;
    read_lines(lines);

    std::vector<char> singleline;
    for(auto & line : lines) singleline.insert(singleline.end(), line.begin(), line.end());

    int total_instructions = 0;
    {
        auto line = singleline;
        for(int width = 1; width <= line.size(); width++)
        {
            bool good = true;
            for(int c = 0; c < width; c++)
            {
                char ch = '?';
                for(int r = 0; r * width + c < line.size(); r++)
                {
                    char chl = line[r * width + c];
                    if(chl != '?')
                    {
                        if(ch == '?')
                        {
                            ch = chl;
                        }
                        else
                        {
                            if(ch != chl)
                            {
                                good = false;
                                goto width_end;
                            }
                        }
                    }
                }
            }
            width_end: ;
            if(good)
            {
                total_instructions += width;
                break;
            }
        }
    }

    printf("%d\n", total_instructions);



    tm.stop();
    printf("Time: %.3f ms\n", tm.get_time_ms());

    return 0;
}

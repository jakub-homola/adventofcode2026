#include "../helpers/helpers.hpp"



int main()
{
    timer tm;
    tm.start();



    std::vector<std::string> lines = read_lines();

    std::vector<char> str(strchr(lines[0].c_str(), ':') + 2, lines[0].c_str() + lines[0].length());
    int pw_start;
    sscanf(strchr(lines[1].c_str(), ':') + 2, "%d", &pw_start);
    int pw_length;
    sscanf(strchr(lines[2].c_str(), ':') + 2, "%d", &pw_length);
    int pw_end = pw_start + pw_length;

    int step = 1;
    while(str.size() < pw_end)
    {
        for(int i = step - 1; i >= 0; i--)
        {
            str.push_back(str[step + i - 1]);
        }
        step++;
    }

    // for(int i = 0; i < str.size(); i++)
    // {
    //     printf("%c", str[i]);
    // }
    // printf("\n");
    for(int i = pw_start-1; i < pw_end-1; i++)
    {
        printf("%c", str[i]);
    }
    printf("\n");



    tm.stop();
    printf("Time: %.3f ms\n", tm.get_time_ms());

    return 0;
}

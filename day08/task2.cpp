#include "../helpers/helpers.hpp"



int64_t get_prev_idx(int64_t curr_idx, int64_t pattern_size)
{
    int64_t idx_absolute = curr_idx - pattern_size;
    int64_t d = 1 + 8 * idx_absolute;
    int64_t n = (1 + sqrt(d)) / 2;
    int64_t next_triangle_num = n * (n+1) / 2;
    n += next_triangle_num - idx_absolute - 1;
    return n;
}



int main()
{
    timer tm;
    tm.start();



    std::vector<std::string> lines = read_lines();

    std::vector<char> str(strchr(lines[0].c_str(), ':') + 2, lines[0].c_str() + lines[0].length());
    int64_t pw_start;
    sscanf(strchr(lines[1].c_str(), ':') + 2, "%ld", &pw_start);
    pw_start += 100000000000000;
    int64_t pw_length;
    sscanf(strchr(lines[2].c_str(), ':') + 2, "%ld", &pw_length);
    int64_t pw_end = pw_start + pw_length;


    int pattern_size = str.size();

    int step = 1;
    while(str.size() < 100 * pattern_size)
    {
        for(int i = step - 1; i >= 0; i--)
        {
            str.push_back(str[step + i - 1]);
        }
        step++;
    }

    for(int64_t i = pw_start; i < pw_end; i++)
    {
        int64_t j = i;
        while(j >= str.size())
        {
            j = get_prev_idx(j, pattern_size);
        }
        printf("%c", str[j]);
    }
    printf("\n");



    tm.stop();
    printf("Time: %.3f ms\n", tm.get_time_ms());

    return 0;
}

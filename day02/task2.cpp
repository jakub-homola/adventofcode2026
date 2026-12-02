#include "../helpers/helpers.hpp"


int char_to_int(char c)
{
    switch(c)
    {
        case 'r': return 0;
        case 'o': return 1;
        case 'y': return 2;
        case 'g': return 3;
        case 'b': return 4;
        case 'v': return 5;
    }
    return 17;
}



int main()
{
    timer tm;
    tm.start();

    std::vector<std::string> lines = read_lines();
    std::string line = lines.front();

    std::vector<int> counts(6, 0);

    for(char c : line)
    {
        counts[char_to_int(c)]++;
    }

    int distance = 0;

    int prev = 0;
    for(int i = 0; i < 6; i++)
    {
        if(counts[i] != 0)
        {
            distance += 6 * counts[i] - i + prev;
            prev = i;
        }
    }

    printf("%d\n", distance);



    tm.stop();
    printf("Time: %.3f ms\n", tm.get_time_ms());

    return 0;
}

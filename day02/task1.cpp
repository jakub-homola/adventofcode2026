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

    int distance = 0;
    int curr = char_to_int('r');

    for(char c : lines.front())
    {
        int next = char_to_int(c);
        int d = (next + 6 - curr) % 6;
        if(d == 0) d = 6;
        distance += d;
        curr = next;
    }

    printf("%d\n", distance);



    tm.stop();
    printf("Time: %.3f ms\n", tm.get_time_ms());

    return 0;
}

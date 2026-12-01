#include "../helpers/helpers.hpp"



int main()
{
    timer tm;
    tm.start();



    std::vector<std::string> lines = read_lines();

    std::vector<int> ids;
    for(std::string & line : lines)
    {
        ids.push_back(atoi(line.c_str()));
    }

    std::unordered_map<int,int> histogram;
    for(int id : ids)
    {
        auto it = histogram.find(id);
        if(it == histogram.end())
        {
            histogram.insert({id,1});
        }
        else
        {
            it->second++;
        }
    }

    std::vector<std::pair<int,int>> hist_sorted(histogram.begin(), histogram.end());
    std::sort(hist_sorted.begin(), hist_sorted.end(), [](auto & l, auto & r){ return l.second < r.second; });
    
    int result = 1;
    for(int i = 0; i < 3; i++)
    {
        result *= hist_sorted[i].first;
    }

    printf("%d\n", result);



    tm.stop();
    printf("Time: %.3f ms\n", tm.get_time_ms());

    return 0;
}

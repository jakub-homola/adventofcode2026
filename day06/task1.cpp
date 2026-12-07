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

    // the input is square, dont need to deal with rectangular inputs
    while(connections.size() > 1)
    {
        std::vector<int> corners_edges;
        for(auto & it : connections)
        {
            if(it.second.size() < 4)
            {
                corners_edges.push_back(it.first);
            }
        }
        for(int c : corners_edges)
        {
            auto it = connections.find(c);
            for(auto d : it->second)
            {
                auto itit = connections.find(d);
                itit->second.erase(std::find(itit->second.begin(), itit->second.end(), c));
            }
            connections.erase(it);
        }
    }

    printf("%d\n", connections.begin()->first);



    tm.stop();
    printf("Time: %.3f ms\n", tm.get_time_ms());

    return 0;
}

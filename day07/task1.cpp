#include "../helpers/helpers.hpp"



struct waypoint
{
    char type; // Absolute, Relative, Between
    int r;
    int c;
    char * w1;
    char * w2;
};



struct char_hasher
{
    size_t operator()(const char * str) const
    {
        size_t ret = 0;
        for(const char * s = str; *s != '\0'; s++) ret = 31 * ret + *s;
        return ret;
    }
};
struct char_comp
{
    bool operator()(const char * s1, const char * s2) const
    {
        return strcmp(s1, s2) == 0;
    }
};



int main()
{
    timer tm;
    tm.start();

    std::vector<std::string> lines = read_lines();

    std::unordered_map<const char*,waypoint,char_hasher,char_comp> waypoints_done;
    std::vector<std::pair<const char*,waypoint>> waypoints_todo;

    for(std::string & line : lines)
    {
        char * lstr = line.data();
        char * at = strstr(lstr, "at");
        char * between = strstr(lstr, "between");
        char * from = strstr(lstr, "from");
        if(at != nullptr)
        {
            // ABCDE is at 10606,13707
            char * space = strchr(lstr, ' ');
            *space = '\0';
            waypoint w;
            w.type = 'A';
            sscanf(at + 3, "%d,%d", &w.r, &w.c);
            waypoints_done.insert({lstr, w});
        }
        if(between != nullptr)
        {
            // ABCDE is between GHIJK and LMNOP
            char * space1 = strchr(lstr, ' ');
            *space1 = '\0';
            waypoint w;
            w.type = 'B';
            w.w1 = strchr(between, ' ') + 1;
            char * space2 = strchr(w.w1, ' ');
            *space2 = '\0';
            w.w2 = space2 + 5;
            waypoints_todo.push_back({lstr, w});
        }
        if(from != nullptr)
        {
            // ABCDE is -91,+60 from FGHIJ
            char * space = strchr(lstr, ' ');
            *space = '\0';
            waypoint w;
            w.type = 'R';
            sscanf(space + 3, "%d,%d", &w.r, &w.c);
            w.w1 = from + 5;
            waypoints_todo.push_back({lstr, w});
        }
    }

    while(waypoints_todo.size() > 0)
    {
        for(int i = waypoints_todo.size() - 1; i >= 0; i--)
        {
            const char * name = waypoints_todo[i].first;
            waypoint & w = waypoints_todo[i].second;
            if(w.type == 'R')
            {
                auto it = waypoints_done.find(w.w1);
                if(it != waypoints_done.end())
                {
                    w.type = 'A';
                    w.r += it->second.r;
                    w.c += it->second.c;
                    waypoints_done.insert({name, w});
                    std::swap(waypoints_todo[i], waypoints_todo[waypoints_todo.size()-1]);
                    waypoints_todo.pop_back();
                }
                continue;
            }
            if(w.type == 'B')
            {
                auto it1 = waypoints_done.find(w.w1);
                auto it2 = waypoints_done.find(w.w2);
                if(it1 != waypoints_done.end() && it2 != waypoints_done.end())
                {
                    w.type = 'A';
                    w.r = (it1->second.r + it2->second.r) / 2;
                    w.c = (it1->second.c + it2->second.c) / 2;
                    waypoints_done.insert({name, w});
                    std::swap(waypoints_todo[i], waypoints_todo[waypoints_todo.size()-1]);
                    waypoints_todo.pop_back();
                }
                continue;
            }
        }
        auto shovel_it = waypoints_done.find("SHOVEL");
        if(shovel_it != waypoints_done.end())
        {
            waypoint & w = shovel_it->second;
            printf("%d,%d\n", w.r, w.c);
            break;
        }
    }



    tm.stop();
    printf("Time: %.3f ms\n", tm.get_time_ms());

    return 0;
}

#include "../helpers/helpers.hpp"



struct button
{
    char type; // Digit, Multiply, diVide, Change, Oct, Backspace
    int arg1;
    int arg2;
};



int modify_number(int curr, button & b)
{
    if(b.type == 'D') return 10 * curr + b.arg1;
    if(b.type == 'M') return curr * b.arg1;
    if(b.type == 'V') return curr / b.arg1;
    if(b.type == 'B') return curr / 10;
    if(b.type == 'O')
    {
        char str[100];
        snprintf(str, sizeof(str), "%o", curr);
        return atoi(str);
    }
    if(b.type == 'C')
    {
        if(curr == 0 && b.arg1 == 0) return b.arg2;
        int dec = 1;
        int num = 0;
        while(dec <= curr)
        {
            int dig = (curr / dec) % 10;
            if(dig == b.arg1) dig = b.arg2;
            num += dec * dig;
            dec *= 10;
        }
        return num;
    }
    return -1;
}



void find_next_numbers(std::vector<button> & buttons, std::unordered_set<int> & curr_numbers, std::unordered_set<int> & next_numbers)
{
    for(int num : curr_numbers)
    {
        for(button & b : buttons)
        {
            int next = modify_number(num, b);
            if(next >= 10000) next = num;
            next_numbers.insert(next);
        }
    }
}



int main()
{
    timer tm;
    tm.start();

    std::string input = read_lines().front();

    std::vector<char *> buttons_str = split_string(input.data(), ' ');
    for(char * & b : buttons_str) b++;
    for(char * b : buttons_str) b[strlen(b)-1] = '\0';

    std::vector<button> buttons;
    for(char * b : buttons_str)
    {
        if(strlen(b) == 1) buttons.push_back({'D', atoi(b), 0});
        else if(b[0] == '*') buttons.push_back({'M', atoi(b+1), 0});
        else if(b[0] == '/') buttons.push_back({'V', atoi(b+1), 0});
        else if(strcmp(b, "oct") == 0) buttons.push_back({'O', 0, 0});
        else if(strcmp(b, "bksp") == 0) buttons.push_back({'B', 0, 0});
        else buttons.push_back({'C', atoi(b), atoi(b+3)});
    }

    std::unordered_set<int> all_numbers;
    std::unordered_set<int> curr_numbers;

    all_numbers.insert(0);
    curr_numbers.insert(0);

    while(true)
    {
        std::unordered_set<int> next_numbers;
        find_next_numbers(buttons, curr_numbers, next_numbers);

        std::unordered_set<int> new_numbers;
        for(int next : next_numbers)
        {
            if(all_numbers.find(next) == all_numbers.end())
            {
                new_numbers.insert(next);
                all_numbers.insert(next);
            }
        }
        if(new_numbers.size() == 0)
        {
            break;
        }
        curr_numbers = new_numbers;
    }

    int result = 0;
    for(int num : all_numbers) result += num;
    printf("%d\n", result);




    tm.stop();
    printf("Time: %.3f ms\n", tm.get_time_ms());

    return 0;
}

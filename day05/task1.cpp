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



void find_numbers(std::vector<button> & buttons, std::vector<int> & curr_buttons, std::unordered_set<int> & possible_numbers, int max_len)
{
    if(curr_buttons.size() == max_len)
    {
        int num = 0;
        for(int idx : curr_buttons)
        {
            num = modify_number(num, buttons[idx]);
        }
        possible_numbers.insert(num);
        return;
    }
    for(int i = 0; i < buttons.size(); i++)
    {
        curr_buttons.push_back(i);
        find_numbers(buttons, curr_buttons, possible_numbers, max_len);
        curr_buttons.pop_back();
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

    std::vector<int> curr_buttons;
    std::unordered_set<int> possible_numbers;

    find_numbers(buttons, curr_buttons, possible_numbers, 3);

    int result = 0;
    for(int num : possible_numbers) result += num;
    printf("%d\n", result);




    tm.stop();
    printf("Time: %.3f ms\n", tm.get_time_ms());

    return 0;
}

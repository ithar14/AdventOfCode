#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include <unordered_map>
#include <algorithm>
#include <chrono>

std::vector<std::string> get_input(std::string input, char delim)
{
    std::string val;
    std::stringstream ss(input);
    std::vector<std::string> vals;
    while (std::getline(ss, val, delim))
    {
        vals.push_back(val);
    };
    return vals;
}

std::unordered_map<std::string, int> occurences(std::vector<std::string> vals)
{
    std::unordered_map<std::string, int> ids;
    for (auto val : vals)
    {
        ids[val] += 1;
    }
    return ids;
}

std::vector<std::pair<std::string, int>> sort_vals(std::unordered_map<std::string, int> ids, bool part1 = true)
{
    std::vector<std::pair<std::string, int>> items(ids.begin(), ids.end());

    std::sort(items.begin(), items.end(), [part1](const std::pair<std::string, int> &a, const std::pair<std::string, int> &b)
              { return part1 ? a.second > b.second : a.second < b.second; });
    return items;
}

int main()
{

    std::string input = R"(57
57
55
57
76
78
57
45
43
78
43
76
43
78
57
45
57
76
43
43
76)";

    bool part1 = false;

    std::vector<std::string> vals = get_input(input, '\n');

    auto start = std::chrono::steady_clock::now();

    std::unordered_map<std::string, int> ids = occurences(vals);

    std::vector<std::pair<std::string, int>> items = sort_vals(ids, part1 = part1);

    items.resize(3);

    int mult=1;
    for(auto it = items.rbegin(); it != items.rend(); ++it){
        mult*=std::stoi(it->first);
    }
    
    std::cout<<mult<<std::endl;
    
    auto end = std::chrono::steady_clock::now();
    std::chrono::duration<double> elapsed = end - start;
    printf("%.10f s", elapsed.count());

    return 0;
}
# 2026 write-up

## day 2
### python
- The robot starts at a red waypoint. Sends it to the front of the stack.
- get the index of the first instruction from the waypoints.
- we repeat the waypoint list 2 times to keep the circulating indexes loop around.
- the distance between 2 instructions is the index of the 2'nd instruction, within the truncated waypoints list at the 1'st instruction. Or create a wrap around with `(path[p2]-path[p1]-1)%6+1` where `path = {'r': 0, 'o': 1, 'y': 2, 'g': 3, 'b': 4, 'v': 5}`.
```python
program = list("obbvb")
ways = list("roygbv")
def distance(ways, program):
dist = (ways*2)[1:].index(program[0])+1
for p1, p2 in zip(program, program[1:]):
new = (ways*2)[ways.index(p1)+1:]
dist+=new.index(p2)+1
print("distance = %d"%dist)
return dist
```
- part 2 is just rearranging the program instruction based on the waypoints position and repeating part1 with the new program.
```python
order =zip(program,[path.index(p)+1 for p in program])
new_program = [p[0] for p in sorted(order, reverse=True, key= lambda k : k[1])]
```

**for 939 program steps: {part1: 0.06s, part2: 0.09s}**

## day 1
### python

#### solution 1 (slow)
```python
part1=True
ids={}
for v in vals:
ids.update({v:vals.count(v)})
ids=sorted(ids, reverse=part1, key=lambda k : ids[k])
mult=1
for i in ids[:3]: # top 3
mult*=int(i)
print(mult)
```
**for a dataset of 1983 ID numbers: {part1: 8.32s, part2: 6.83s}**

#### solution 2 (fast)
- solution for occurrences list.count() takes $O(n^2)$, since it's nested 2 for loops.
- fixed with dict lookup/ hash map $O(n)$
- sorted() is already $O(n\ logn)$
- and the product of elements of the top 3 is $O(3)$
> choosing the data structure cuts the time, a list takes a for loop to check if a value exist $O(n)$, while a dict takes jumps straight to the key $O(1)$
```python
part1=True
ids={}
for v in vals:
ids[v]=ids.get(v,0)+1
ids=sorted(ids, reverse=part1, key=lambda k : ids[k])
mult=1
for i in ids[:3]:
mult*=int(i)
print(mult)
```
**for a dataset of 1983 ID numbers: <mark>{part1: 0.05s, part2: 0.04s}</mark>**


### c++
- getting the input :
- for a multiline string, use raw string literal `std::string input=R"( )"` or `""` or `" \` for each line.
- for each line we get the val `while(std::getline(std::stringstream(input), val, '\n'))` until the end of the string `eofbit`.
- getline() takes char for the delimiter, and `""` is for strings and `''` is for chars.
- `stringstream` dissects a string into a sequence of chars
```cpp
std::vector<std::string> get_input(std::string input, char delim){
std::string val;
std::stringstream ss(input);
std::vector<std::string> vals;
while(std::getline(ss,val,delim)){
vals.push_back(val);
};
return vals;
}
```
- get the occurrences count with a hash map `unordered_map`
```cpp
std::unordered_map<std::string, int> occurences(std::vector<std::string> vals){
std::unordered_map<std::string, int> ids;
for(auto val: vals){
ids[val] += 1;
}
return ids;
}
```
- sorting the map, always sorts by the keys so:
- turn the map into a vector with {key, val} pairs with `std::pair<std::string, int>`
- items.begin() and items.end() are the start and end of the map respectively.
- we can reverse the sorting by using `.rbegin()` and `.rend()`
- the sort function has a custom lambda that compares all the values of each key, just as we did in the python solutions.

```cpp
std::vector<std::pair<std::string, int>> sort_vals(std::unordered_map<std::string, int> ids, bool part1 = true){
std::vector<std::pair<std::string, int>> items(ids.begin(), ids.end());

std::sort(items.begin(), items.end(), [part1](const std::pair<std::string,int>& a, const std::pair<std::string,int>& b) {
return part1? a.second > b.second: a.second < b.second;
});
return items;
}
```

**for a dataset of 1983 ID numbers: <mark>{part1: 0.00082 s, part2: 0.00050 s}</mark>**
from time import time

puzzle_input="""obbvb"""

program = list(puzzle_input)

ways = list("roygbv")
path=ways.copy()[1:]
path.append("r") # "oygbvr"

def distance(ways, program):
    dist = (ways*2).index(program[0])+1
    for p1, p2 in zip(program, program[1:]):
        new = (ways*2)[ways.index(p1)+1:]
        dist+=new.index(p2)+1
    print("distance = %d"%dist)
    return dist

print("... part1 ...")    
part1 = distance(path, program)

print("... part2 ...")  
order =zip(program,[path.index(p)+1 for p in program])
new_program = [p[0] for p in sorted(order, reverse=True, key= lambda k : k[1])]
part2 = distance(path, new_program)
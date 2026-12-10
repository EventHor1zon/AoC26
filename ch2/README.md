Challenge 2: Sounds like it could be ring time? Challenging myself to execute this as fast as possible

First attempt:

Only a handful of offsets so I made an offset table because pointer access 
faster than modulus. This feels a little like pre-gaming but I'm okay with it.

user@exMachina:~/Code/AoC26/ch2$ ./ch2solver2 input.txt 
Total steps: 3228
Time taken: 0.00001354s (2nd run after caching)

Second attempt:

Use some memory and stop being so embedded-focused! Ditch the 
switch statement for a table which maps ascii value offsets 
to the rgb step size. Read the entire file into a buffer instead 
of byte by byte.

user@exMachina:~/Code/AoC26/ch2$ ./ch2solver2 input.txt 
Total steps: 3228
Time taken: 0.00000757s (2nd run after caching)

Third attempt: 

Abandon checking valid, we know the last char is 
a newline so read until N-1. Use fcntl for lower level 
file access. 

user@exMachina:~/Code/AoC26/ch2$ ./ch2solver3 input.txt 
Total steps: 3228
Time taken: 0.00000304s

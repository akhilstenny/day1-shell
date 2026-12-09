Day 1
learning basicss

## Known Limitations
-'ls |wc -l': ls gets |, wc and -l as arguments so it tries to list files named | and wc which dont exist

-'echo hello > out.txt': echo gets three arguments as hello,>,out.txt and just printed them instead of creating a file

-'echo "hello world": echo again gets arguments as "hello and world" therefore it just prints those two on the screen

-'cd ~': chdir gets the argument as ~ therefore it looks for the folder named ~ in the current folder and as it doesnt find that particular folder it throws an error
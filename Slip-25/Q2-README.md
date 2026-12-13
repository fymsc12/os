# Q2: Redirect standard output to output.txt using open() and dup2()

## Explanation (Simple English)

open() creates output.txt. dup2() makes standard output (file descriptor 1) refer to that file, so printf() writes into it.

## Compile

```bash
gcc Q2.c -o q2
```

## Run

```bash
./q2
```


# Q2: Implement ls -l | wc -l using fork(), pipe() and exec()

## Explanation (Simple English)

Two children are created. The first redirects stdout to the pipe and runs ls -l; the second redirects stdin from the pipe and runs wc -l.

## Compile

```bash
gcc Q2.c -o q2
```

## Run

```bash
./q2
```


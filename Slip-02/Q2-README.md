# Q2: Catch first Ctrl-C and exit on the second

## Explanation (Simple English)

sigaction() installs a SIGINT handler. The first Ctrl-C prints a message; the second exits the program.

## Compile

```bash
gcc Q2.c -o q2
```

## Run

```bash
./q2
```


# Q2: Block Ctrl-C and Ctrl-\\ while executing ls -l | wc -l

## Explanation (Simple English)

The parent blocks SIGINT and SIGQUIT before creating the pipeline. Both child processes inherit the blocked signal mask while the commands execute.

## Compile

```bash
gcc Q2.c -o q2
```

## Run

```bash
./q2
```


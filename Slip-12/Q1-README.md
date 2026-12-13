# Q1: Display terminated child process exit status

## Explanation (Simple English)

The child exits with a chosen status. The parent calls waitpid(), then WIFEXITED() and WEXITSTATUS() to read it.

## Compile

```bash
gcc Q1.c -o q1
```

## Run

```bash
./q1
```


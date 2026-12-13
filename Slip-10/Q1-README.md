# Q1: Execute two commands connected by a pipe

## Explanation (Simple English)

The first child sends its standard output to the pipe and executes command one. The second reads from the pipe and executes command two.

## Compile

```bash
gcc Q1.c -o q1
```

## Run

```bash
./q1 ls wc
```


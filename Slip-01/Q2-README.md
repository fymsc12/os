# Q2: Child sends SIGALRM to parent

## Explanation (Simple English)

The parent installs a SIGALRM handler. The child waits briefly and sends SIGALRM to its parent with kill(). The parent catches it and waits for the child.

## Compile

```bash
gcc Q2.c -o q2
```

## Run

```bash
./q2
```


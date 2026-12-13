# Q2: Run a command with a five-second timeout

## Explanation (Simple English)

The child replaces itself with the requested command using execvp(). The parent sets a five-second alarm and handles child completion. This teaching example reports completion; a command still running at the timeout should be terminated explicitly in a production version.

## Compile

```bash
gcc Q2.c -o q2
```

## Run

```bash
./q2 sleep 2
```


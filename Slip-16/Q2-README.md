# Q2: Child handles SIGHUP, SIGINT and SIGQUIT

## Explanation (Simple English)

The child installs handlers for SIGHUP, SIGINT and SIGQUIT. The parent sends HUP/INT periodically and finally sends QUIT so the child prints its termination message.

## Compile

```bash
gcc Q2.c -o q2
```

## Run

```bash
./q2
```


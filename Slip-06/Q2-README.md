# Q2: Create n children and report cumulative user/kernel CPU time

## Explanation (Simple English)

The parent creates children one at a time and uses wait4() to collect each child's resource usage. User and system CPU times are added and displayed.

## Compile

```bash
gcc Q2.c -o q2
```

## Run

```bash
./q2 3
```


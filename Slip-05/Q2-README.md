# Q2: Send three messages from child to parent using an unnamed pipe

## Explanation (Simple English)

pipe() creates a read end and write end. The child writes three null-terminated messages; the parent reads and prints them.

## Compile

```bash
gcc Q2.c -o q2
```

## Run

```bash
./q2
```


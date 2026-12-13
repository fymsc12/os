# Q2: Display file properties using stat()

## Explanation (Simple English)

stat() fills a struct stat with inode, hard-link count, permissions, size and timestamps. ctime() converts each timestamp into readable text.

## Compile

```bash
gcc Q2.c -o q2
```

## Run

```bash
./q2 file1.txt
```


# Q1: Display file properties using stat()

## Explanation (Simple English)

stat() fills a struct stat with inode, hard-link count, permissions, size and timestamps. ctime() converts each timestamp into readable text.

## Compile

```bash
gcc Q1.c -o q1
```

## Run

```bash
./q1 file1.txt
```


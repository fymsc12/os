# Q2: Identify file type using stat()

## Explanation (Simple English)

lstat() obtains metadata without following a symbolic link. S_IS* macros identify directory, device, regular file, FIFO, link or socket.

## Compile

```bash
gcc Q2.c -o q2
```

## Run

```bash
./q2 file1.txt
```


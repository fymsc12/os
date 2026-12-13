# Q1: Print file type and inode number for command-line filenames

## Explanation (Simple English)

Accept one or more file names as command-line arguments. lstat() reads metadata, then S_IS* macros identify the file type and st_ino gives the inode number.

## Compile

```bash
gcc Q1.c -o q1
```

## Run

```bash
./q1 file1.txt file2.txt
```


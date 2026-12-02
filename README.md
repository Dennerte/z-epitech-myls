# My LS

A C implementation of a subset of the Unix `ls` command. It parses command-line options, reads directory entries and file metadata, sorts entries, and formats the listing. The system-facing code is separated from the output and sorting helpers.

Completed as part of the Epitech Barcelona minor.

## Techniques covered

- Unix directory traversal and file metadata inspection.
- Command-line option parsing, sorting, and formatting directory listings.

## Build and run

From the repository root in a Linux shell, with Make and Clang installed:

```sh
make
./my_ls -la .
```

# ctools

> Unix system tools rebuilt from scratch in C, as a hands-on path into systems programming, reverse engineering, and vulnerability research.

Each tool is a small clone of a classic Unix utility. The goal is not to replace the originals: it's to understand, byte by byte, what they do, and to learn how C programs break.

```
mycat ──► myhexdump ──► myls ──► ELF parser ──► malloc ──► shell ──► debugger
 I/O       bytes &       dirs &    binary         heap        processes   ptrace
           formats       metadata  formats        internals
```

---

## Tools

| Tool | Clone of | What it does | Status |
|------|----------|--------------|:------:|
| [`mycat`](mycat/) | `cat` | Concatenates files (or stdin) to stdout | ✅ |
| [`myhexdump`](myhexdump/) | `xxd` | Hex + ASCII dump of any file, byte-exact with `xxd` | ✅ |
| [`myls`](myls/) | `ls -l` | Long-format directory listing: permissions, links, owner, group, size, mtime, total | ✅ |
| `myelf` | `readelf -h` | Parse and decode the ELF header of a binary | 🔜 |

---

## Build

Every tool is a single C file with no dependencies beyond libc. Built and tested on Linux (Ubuntu on WSL2).

```bash
cd mycat
gcc -Wall -Wextra -Werror -g -fsanitize=address,undefined -o mycat mycat.c
```

| Flag | Why |
|------|-----|
| `-Wall -Wextra` | Turn on the compiler's bug-finding warnings |
| `-Werror` | Refuse to build until every warning is fixed |
| `-g` | Debug info for `gdb` and readable sanitizer reports |
| `-fsanitize=address,undefined` | Catch overflows, use-after-free, and undefined behavior at runtime |

---

## Usage

### `mycat`
```bash
./mycat a.txt b.txt          # print files in order
echo hi | ./mycat            # read stdin
./mycat a.txt missing.txt    # error on stderr, keeps going, exit code 1
```

### `myhexdump`
```bash
./myhexdump /bin/ls | head -n 2
00000000: 7f45 4c46 0201 0100 0000 0000 0000 0000  .ELF............
00000010: 0300 3e00 0100 0000 ...
```

### `myls`
```bash
./myls /etc
total 812
drwxr-xr-x 3 root root 4096 Dec 16 10:30 apt
-rw-r--r-- 1 root root 3028 Dec 12 08:11 passwd
```

### Verify against the real tools
```bash
diff <(./mycat /bin/ls)     <(cat /bin/ls) && echo SAME
diff <(./myhexdump /bin/ls) <(xxd /bin/ls) && echo SAME
```

---

## Design principles

- **Fixed-size buffers, streamed in chunks.** Never trust input to say how big it is.
- **Check every return value.** `fopen`, `fread`, `stat`, `snprintf`, `getpwuid`: anything can fail.
- **Caller owns the buffer.** Functions write into memory the caller provides, with an explicit size.
- **Errors go to stderr, with a reason.** `tool: name: strerror(errno)`, and a non-zero exit code.
- **Zero warnings.** If the compiler complains, it's usually right.

---

## Lessons learned

Bugs written (and fixed) while building these tools, and the vulnerability class each one belongs to:

| Bug | Where | Vulnerability class |
|-----|-------|---------------------|
| Returning a pointer to a local array | `get_path` | Use-after-return / dangling pointer |
| `fprintf(stderr, filename)` | `mycat` errors | Format string |
| Stack array sized from file length | `mycat` (whole-file version) | Stack exhaustion / stack clash |
| `content[-1]` when `ftell` fails on a pipe | `mycat` (whole-file version) | Out-of-bounds write |
| Writing `sizeof buf` instead of bytes read | `mycat` | Information leak (Heartbleed-style over-read) |
| Using `struct stat` after a failed `stat()` | `myls` | Uninitialized memory disclosure |
| `sizeof` on a pointer parameter | `myls` | Silent truncation |
| `char` holding byte `0xFF` → prints `ffffffff` | `myhexdump` | Sign extension |
| `mode & S_IRUSR != 400` | `myls` | Operator precedence logic bug |

---

## Roadmap

- [x] `mycat`: file I/O, `argv`, error handling
- [x] `myhexdump`: bytes, hex formatting, `unsigned char`
- [x] `myls`: directories, `stat`, bit masks, two-pass scan
- [ ] `myelf`: ELF header parsing, structs over raw bytes
- [ ] `mymalloc`: heap allocator internals
- [ ] `mysh`: `fork` / `exec` / pipes / signals
- [ ] `myscan`: sockets and networking
- [ ] `mydbg`: a tiny debugger built on `ptrace`

---

## References

- *The Linux Programming Interface*, Michael Kerrisk
- *The C Programming Language*, Kernighan & Ritchie
- `man 2 stat`, `man 3 readdir`, `man 3 strftime`, `man 5 elf`
- GNU coreutils source: [`ls.c`](https://github.com/coreutils/coreutils/blob/master/src/ls.c), [`cat.c`](https://github.com/coreutils/coreutils/blob/master/src/cat.c)

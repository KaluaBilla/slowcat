# slowcat
Cat command but slowdown

- This program can control the stdout speed while catting any file.
- Compile
```
clang -o slowcat slowcat.c
```
## Usage
- Usage is simple
```
slowcat -s <speed> /path/to/file
```
- `<speed>` here is numerical value which gets interpreted as chracters per second
- also you can pipe into it
```
cat /some/file | slowcat -s <speed>
```

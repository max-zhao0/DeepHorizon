# Windows

```
cl .\private\helloworld.cpp /Fo:private\ /Fe:private\ /std:c++20 /utf-8 /EHsc
.\private\helloworld.exe
```

```
cl .\src\programs\test_moves.cpp /Fo:bin\ /Fe:bin\ /std:c++20 /utf-8 /EHsc /Isrc
.\bin\test_moves.exe
```

# MacOS

```
g++ -std=c++20 -Wall -Wextra -g -Isrc src/programs/test_board.cpp -o bin/test_board.exe
`````
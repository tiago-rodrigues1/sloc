# Introduction

SLOC is a command-line tool that analyzes C and C++ source files. It counts the number of blank lines, code lines, comment lines, documentation comment lines, and total lines in each file.

# Author(s)

Tiago Rodrigues dos Santos

tiago.rodrigues.709@ufrn.edu.br 

Luisa Ferreira de Souza Santos

luisaferreirass08@gmail.com

# Problems found or limitations

The program currently supports only C and C++ source files. Files written in other programming languages are not supported and will not be processed.

# Grading

| Item                                                | Valor máximo | Valor esperado |
| --------------------------------------------------- | :----------: | :------------: |
| Read one or multiple source file                    |      10      |       10       |
| Read a list of files from a directory               |      10      |       10       |
| Read a list of files recursively from a directory   |      8       |       8        |
| Show help as requested `-h`                         |      4       |       4        |
| Treat error situations                              |      10      |       10       |
| Show correct number of blank lines                  |      5       |       5        |
| Show correct number of comment lines                |      10      |       10       |
| Show correct number of doc comment lines            |      10      |       10       |
| Show correct number of code lines                   |      10      |       10       |
| Show correct number of total lines                  |      5       |       5        |
| Show the type of source file                        |      5       |       5        |
| Show percentages as requested                       |      10      |       10       |
| Show consolidation at the bottom of a table         |      5       |       5        |
| Table is formatted as requested                     |      8       |       8        |
| The project contains at least one struct or classes |      5       |       5        |
| Overall evaluation of the program                   |      5       |       5        |

# Compiling and Running

cmake -S . -B build

cmake --build build

./build/sloc (any file or directory)

### Extra feature
The program truncates the path of long file names. If you want to see the full path, pass the `-f` flag when executing. Note: this could mess up the formatting of the output table.

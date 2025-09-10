Assignment: Bibliography Parser (OOPD Assignment 2)

Description:
------------
This project implements a bibliography parser in C++ that reads .bib files, 
extracts publication information, and displays it in formatted output. 
The implementation avoids standard containers (like <vector>, <map>) and 
instead uses custom classes and memory handling. 

Building:
---------
Option 1: Using Makefile
    make
This generates an executable named 'bibparser_custom'.

Option 2: Manual Compilation
    g++ -std=c++11 *.cpp -o bibparser_custom

Running:
--------
    ./bibparser_custom sample.bib

Where 'sample.bib' is a bibliography input file.

Example:
--------
Input (sample.bib):
    @article{smith2021,
      author = {John Smith},
      title  = {An Example Paper},
      year   = {2021}
    }

Output:
    Title : An Example Paper
    Author: John Smith
    Year  : 2021

Notes:
------
- Requires g++ with C++11 support
- Tested on Linux/WSL
- STL containers not used as per assignment restrictions

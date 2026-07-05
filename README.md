Linear Cryptanalysis HW - Part IV
Small scripts for the practical part of the homework.

sbox_lat.cpp - builds the Linear Approximation Table for the S-box from Part II and prints the best (a, b) mask pair.
data_complexity.cpp - estimates the data complexity from Question 8, using the expected correlation of a random function.
Run
``` g++ -o sbox_lat sbox_lat.cpp ./sbox_lat

g++ -o data_complexity data_complexity.cpp ./data_complexity ```

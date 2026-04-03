# Discrete-Structures-Coding-Assignment-3
This program reads a given graph from the pre determined input. The input determines whether or not the Euler Circuit Exists, and will print the result. If a circuit exists, the program constructs it using Hierholzer’s Algorithm and outputs the sequence of vertices. To run the program, cd "/Users/ryankeleher/Library/CloudStorage/OneDrive-UniversityofOklahoma/CS 2414" g++ -std=c++17 CodingAssignment3.cpp -o coding_assignment3 ./coding_assignment3

Example Input:
5 6  
0 1  
1 2  
2 0  
0 3  
3 4  
4 0  

Expected Output:  
Euler Circuit Exists = True  
Euler Circuit = [0, 4, 3, 0, 2, 1, 0]  

The program successfully reads the input, verifies the Euler Circuit conditions, and outputs the correct circuit, confirming proper functionality.

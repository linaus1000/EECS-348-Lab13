/*
EECS 348 Lab 13
Debugging and Testing a C++ Program
Input: None
Output: Whether or not a student fails the lecture based on attendance records with original and corrected code
Austin Lin
Creation date: 12/1/2025

1) There is a fault in the program as the for loop starts from index 1 instead of index 0 (as arrays in C++ start at index 0)
so it skips the first lecture.
2) A test case that doesn't execute this fault doesn't exist as the program will always skip the first lecture no matter what.
3) A test case that does execute this fault and doesn't result in a error state is having the first lecture being a 1 as only
the number of 0s affect the output. 1,0,1,1,0,0,1,1,1,1
4) A test case that results in an error state but not a failure is having the first lecture be a 0 and having 4 or more 0s in total.
0,1,1,0,0,0,1,1,1,1
5) A test case that results in a failure is having the first lecture be a 0 and only have three 0s in total.
0,1,1,1,1,1,0,1,1,0
*/

#include <iostream>
#include <vector>

using namespace std;

bool fail_lecture_original(const vector<int>& attendance_records) {
    int absent_count = 0;
    for (int i = 1; i < attendance_records.size(); ++i) {
        absent_count += attendance_records[i] == 0;
    }
    return absent_count >= 3;
}

bool fail_lecture_fixed(const vector<int>& attendance_records) {
    int absent_count = 0;
    for (int i = 0; i < attendance_records.size(); ++i) { 
        absent_count += (attendance_records[i] == 0);
    }
    return absent_count >= 3;
}

void run_test(const vector<int>& test) {
    cout << "Test case: ";
    for (int x : test) cout << x << " ";
    cout << "\n";

    bool correct = fail_lecture_fixed(test);
    bool faulty = fail_lecture_original(test);

    cout << "Correct output: " << (correct ? "FAIL" : "PASS") << "\n";
    cout << "Faulty output:  " << (faulty  ? "FAIL" : "PASS") << "\n\n";
}

int main() {
    // Q3
    run_test({1,0,1,1,0,0,1,1,1,1});

    // Q4
    run_test({0,1,1,0,0,0,1,1,1,1});

    // Q5
    run_test({0,1,1,1,1,1,0,1,1,0});

    return 0;
}
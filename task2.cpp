// Lab 13 - Task 2 : Sorting student marks (descending order)
#include <iostream>
#include <string>
using namespace std;

struct Student {
    string name;
    int marks;
};

int comparisons, swaps;     // counters used by the sorting functions

void display(Student a[], int n) {
    for (int i = 0; i < n; i++) {
        cout << a[i].name << "  " << a[i].marks << endl;
    }
}

void bubbleSort(Student a[], int n) {
    comparisons = 0;
    swaps = 0;
    for (int i = 0; i < n - 1; i++) {
        bool swapped = false;
        for (int j = 0; j < n - i - 1; j++) {
            comparisons++;
            if (a[j].marks < a[j + 1].marks) {
                Student temp = a[j];
                a[j] = a[j + 1];
                a[j + 1] = temp;
                swaps++;
                swapped = true;
            }
        }
        if (swapped == false) {
            break;              // already sorted
        }
    }
}

void selectionSort(Student a[], int n) {
    comparisons = 0;
    swaps = 0;
    for (int i = 0; i < n - 1; i++) {
        int max = i;
        for (int j = i + 1; j < n; j++) {
            comparisons++;
            if (a[j].marks > a[max].marks) {
                max = j;
            }
        }
        if (max != i) {
            Student temp = a[i];
            a[i] = a[max];
            a[max] = temp;
            swaps++;
        }
    }
}

void insertionSort(Student a[], int n) {
    comparisons = 0;
    swaps = 0;
    for (int i = 1; i < n; i++) {
        Student key = a[i];
        int j = i - 1;
        while (j >= 0) {
            comparisons++;
            if (a[j].marks < key.marks) {
                a[j + 1] = a[j];        // shift to right
                swaps++;                // shift is counted as swap
                j--;
            } else {
                break;
            }
        }
        a[j + 1] = key;
    }
}

int main() {
    int n = 8;
    Student original[8] = {
        {"Ali", 72}, {"Sara", 95}, {"Ahmed", 60}, {"Fatima", 88},
        {"Usman", 78}, {"Zainab", 91}, {"Hamza", 55}, {"Ayesha", 83}
    };

    cout << "Original list:" << endl;
    display(original, n);

    // three copies of the original list
    Student b[8], s[8], ins[8];
    for (int i = 0; i < n; i++) {
        b[i] = original[i];
        s[i] = original[i];
        ins[i] = original[i];
    }

    bubbleSort(b, n);
    cout << endl << "Bubble Sort:" << endl;
    display(b, n);
    cout << "Comparisons = " << comparisons << endl;
    cout << "Swaps = " << swaps << endl;
    int bubbleComp = comparisons, bubbleSwap = swaps;

    selectionSort(s, n);
    cout << endl << "Selection Sort:" << endl;
    display(s, n);
    cout << "Comparisons = " << comparisons << endl;
    cout << "Swaps = " << swaps << endl;
    int selComp = comparisons, selSwap = swaps;

    insertionSort(ins, n);
    cout << endl << "Insertion Sort:" << endl;
    display(ins, n);
    cout << "Comparisons = " << comparisons << endl;
    cout << "Swaps = " << swaps << endl;
    int insComp = comparisons, insSwap = swaps;

    cout << endl << "Conclusion:" << endl;
    cout << "Bubble    : " << bubbleComp << " comparisons, " << bubbleSwap << " swaps" << endl;
    cout << "Selection : " << selComp << " comparisons, " << selSwap << " swaps" << endl;
    cout << "Insertion : " << insComp << " comparisons, " << insSwap << " swaps" << endl;
    cout << "Selection sort needs the least swaps." << endl;
    cout << "Selection sort has the largest number of comparisons." << endl;
    cout << "Insertion sort is better when N is small." << endl;

    return 0;
}
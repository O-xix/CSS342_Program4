#ifndef SORTS_H
#define SORTS_H

#include <vector>
#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

void IterativeMergeSort(vector<int>& theVector, int first, int last);
void MergeSort(vector<int>& theVector, int first, int last);
void QuickSort(vector<int>& theVector, int first, int last);
void ShellSort(vector<int>& theVector, int first, int last);
void BubbleSort(vector<int>& theVector, int first, int last);
void InsertionSort(vector<int>& theVector, int first, int last);

void merge(vector<int>& theVector, int left, int mid, int right);
int partition(vector<int>& theVector, int low, int high);
void mergei(vector<int>& source, vector<int>& temp, int left_start, int mid, int right_end);


#endif

/*
void IterativeMergeSort(vector<int>& theVector) {
    //1. Make a temp vector.
    //2. Treat each index as a single chunk.
    //3. For each pass, 
}
*/

void ShellSort(vector<int>& theVector, int first, int last) {
    int n = theVector.size();  
    for (int gap = n / 2; gap > 0; gap /= 2) {
        for (int i = first + gap; i <= last; ++i) {  //2. Ensure that the starting point for the inner loop is 'first + gap' to keep the range intact
            int temp = theVector[i];
            int j;
            for (j = i; j >= first + gap && theVector[j - gap] > temp; j -= gap) {  //3. Adjust the indices in the inner loop to stay within the range
                theVector[j] = theVector[j - gap];
            }
            theVector[j] = temp;
        }
    }
}

void BubbleSort(vector<int>& theVector, int first, int last) { 
    bool sorted = false;
    int pass = 1;
    while (!sorted && (pass < theVector.size())) { 
        sorted = true; 
        for (int index = 0; index < theVector.size() - pass; index++) { 
            int nextIndex = index + 1; 
            if (theVector[index] > theVector[nextIndex]) { 
                swap(theVector[index], theVector[nextIndex]); 
                sorted =  false;
            }
        } 
        pass++; 
    }
}


void InsertionSort(vector<int>& theVector, int first, int last) {
    for (int unsorted = 1; unsorted < theVector.size(); unsorted++) {
        int nextItem = theVector[unsorted]; 
        int loc = unsorted; 
        while ((loc > 0) && (theVector[loc - 1] > nextItem)) { 
            theVector[loc] = theVector[loc - 1];
            loc--;
        }
        theVector[loc] = nextItem;
    }
}


void merge(vector<int>& theVector, int first, int mid, int last)  { 
    vector<int> tempVector(theVector.size(), 0); 
    int first1 = first;
    int last1  = mid;
    int first2 = mid + 1;
    int last2  = last;                
    int index = first1;

    while ((first1 <= last1) && (first2 <= last2)) { 
        if (theVector[first1] <= theVector[first2]) {  //1. This comparison was using `tempVector[first1]`, but it should compare the original `theVector[first1]`.
            tempVector[index] = theVector[first1]; 
            first1++; 
        } 
        else { 
            tempVector[index] = theVector[first2]; 
            first2++; 
        }  
        index++; 
    }   
    while (first1 <= last1) { 
        tempVector[index] = theVector[first1]; 
        first1++; 
        index++; 
    } 
    while (first2 <= last2) { 
        tempVector[index] = theVector[first2]; 
        first2++; 
        index++; 
    }  
    for (index = first; index <= last; index++) {
        theVector[index] = tempVector[index]; 
    }
}

void MergeSort(vector<int>& theVector, int first, int last) { 
    if (first < last) { 
        int mid = first + (last - first) / 2;  
        MergeSort(theVector, first, mid);  
        MergeSort(theVector, mid + 1, last); 
        merge(theVector, first, mid, last);  
    }   
}  



void QuickSort(vector<int>& theVector, int first, int last) { 
    if (first < last) {
        int pivotIndex = partition(theVector, first, last); 
        QuickSort(theVector, first, pivotIndex - 1); 
        QuickSort(theVector, pivotIndex + 1, last); 
    }
}

/*
//in-class:
void QuickSort(vector<int>& vec, int first, int last) {
    int mid = (first + last) / 2;
    if (vec[first] > vec[last]) {
        swap(vec[first], vec[last]);
    }
    if (vec[first] > vec[mid]) {
        swap(vec[first], vec[mid]);
    }
    if (vec[mid] > vec[last]) {
        swap(vec[first], vec[last]);
    }
    int pivot = vec[mid];
    swap(vec[mid], vec[last - 1]);

    int left = first + 1;
    int right = left - 2;
    bool done = false;
    while (!done) {
        while (vec[left] < pivot) {
            left++;
        }
        while (vec[right] < pivot) {
            right--;
        }
        if (right > left) {
            swap(vec[left], vec[right]);
            left++;
            right--;
        }
        else {
            done = true;
        }
    }
    swap(vec[left], vec[last - 1]);
    QuickSort(vec, first, left - 1);
    QuickSort(vec, left + 1, last);
}
*/


int partition(vector<int>& theVector, int low, int high) {
    int pivot = theVector[high];
    int i = low - 1;

    for (int j = low; j < high; ++j) {
        if (theVector[j] < pivot) {
            ++i;
            swap(theVector[i], theVector[j]);
        }
    }
    swap(theVector[i + 1], theVector[high]);
    return i + 1;
}


void mergei(vector<int>& source, vector<int>& temp, int left_start, int mid, int right_end) {
    int i = left_start;  
    int j = mid + 1;
    int k = left_start;

    while (i <= mid && j <= right_end) {
        if (source[i] <= source[j]) {
            temp[k++] = source[i++];
        } else {
            temp[k++] = source[j++];
        }
    }

    while (i <= mid) {
        temp[k++] = source[i++];
    }

    while (j <= right_end) {
        temp[k++] = source[j++];
    }
}

void IterativeMergeSort(vector<int>& theVector, int first, int last) {
    int n = theVector.size();
    vector<int> temp(n); 

    for (int curr_size = 1; curr_size < n; curr_size *= 2) {
        for (int left_start = first; left_start <= n - 1; left_start += 2 * curr_size) {  //4. Need to start at the specified first.
            int mid = min(left_start + curr_size - 1, n - 1); 
            int right_end = min(left_start + 2 * curr_size - 1, last);  //5. Ensure the right_end index does not exceed the specified last index.
            
            mergei(theVector, temp, left_start, mid, right_end);  
        }

        for (int i = first; i <= last; i++) {
            theVector[i] = temp[i];  //6. Only copy back the portion of the array between first and last.
        }
    }
}
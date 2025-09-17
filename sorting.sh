#!/bin/bash
#./output <sort> i
#for i in {1..500}; do
#  ./output InsertionSort $((i * 50)) >> insertionsort_data.txt
#done

./output IterativeMergeSort 9 Print

#for i in {1..1000}; do
#  ./output QuickSort $i >> quicksort_data.txt
#done
#max sqrt(INT_MAX)/2 = 23,170

#IterativeMergeSort : iterativemergesort_data.txt 
#MergeSort : mergesort_data.txt (DN)
#QuickSort : quicksort_data.txt
#ShellSort : shellsort_data.txt
#BubbleSort : bubblesort_data.txt
#InsertionSort : insertionsort_data.txt
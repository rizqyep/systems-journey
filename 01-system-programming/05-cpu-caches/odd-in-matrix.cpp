#include <iostream>
#include <stdlib.h>
#include <vector>
#include <thread>

// sample 1 , we will not use local counter per thread
int sumOfOddInMatrix1(std::vector<std::vector<int>> matrix, int rows, int cols){
    const int P = 4;
    int result[P];
    std::thread threads[P];

    int rowsPerThreads = rows / P;
    for(int p = 0 ; p < P ; p++){
        int start = p * rowsPerThreads;
        int end = start + rowsPerThreads;

        threads[p] = std::thread([&matrix, &result, p, start , end , cols](){
            for(int i = start; i < end; i++){
                for(int j=0; j < cols;j++){
                    if(matrix[i][j] % 2 != 0){
                        // The cache line will be marked dirty, everytime write operations occurs here
                        // This is what `false sharing` is, and what makes CPU Cache understanding
                        // is important, especially when ur program is sharing core / threads in it
                        result[p]++;
                    }
                }
            }
        });
    }

    for(int p = 0; p < P; p++){
        threads[p].join();
    }

    int total = 0;
    for(int p = 0; p < P;p++) total+=result[p];

    return total;
}

// To avoid false sharing, we give each threads, a local counter, so it will only access and write into it result array, once
int sumOfOddInMatrix2(std::vector<std::vector<int>> matrix, int rows, int cols){
    const int P = 4;
    int result[P];
    std::thread threads[P];

    int rowsPerThreads = rows / P;
    for(int p = 0 ; p < P ; p++){
        int start = p * rowsPerThreads;
        int end = start + rowsPerThreads;

        threads[p] = std::thread([&matrix, &result, p, start , end , cols](){
            // the fix for the `false sharing` , is to reduce the `dirty` marking of cache line
            // hence, just give each threads , a local counter
            // this local counter is safe, since this will be in a private cpu register for this thread only
            // and not `shared` , which in turns will not pollute cache lines for other threads
            int localResult = 0;
            for(int i = start; i < end; i++){
                for(int j=0; j < cols;j++){
                    if(matrix[i][j] % 2 != 0){
                        // update the local here
                       localResult++;
                    }
                }
            }
            // and only access the `shared` resource, once a thread has been completed
            // the number of occurence we mark the cache line dirty are just P (number of threads)
            result[p] += localResult;
        });
    }

    for(int p = 0; p < P; p++){
        threads[p].join();
    }

    int total = 0;
    for(int p = 0; p < P;p++) total+=result[p];

    return total;
}


int main(){
    std::vector<std::vector<int>> matrix = {
        {1,2,3,4},
        {5,6,7,8},
        {9,10,11,12},
        {9,10,11,12},
        {9,10,11,12},
        {9,10,11,12},
        {9,10,11,12},
    };

    int totalOdd = sumOfOddInMatrix1(matrix, 7, 4);

    std::cout << "Total Odd " << totalOdd;
}


// Source of lesson : Scott Meyer's Talk - CPU Caches and Why You Care

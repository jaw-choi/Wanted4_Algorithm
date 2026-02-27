#include <iostream>
#include <algorithm>

// Make Heap
/*
* arr : array
* len : num of array
* idx : current index
*/

// 배열 항목 출력 함수.
void PrintArray(int* array, int length)
{

    for (int ix = 0; ix < length; ++ix)
    {
        std::cout << array[ix];

        // 마지막 원소 전까지는 콤마 출력.
        if (ix < length - 1)
        {
            std::cout << ", ";
        }
    }

    std::cout << "\n";
}

void Heapify(int* arr, int len, int idx)
{
    // Todo
    while (true)
    {
        // 최대 힙
        int largest = idx;

        // 자손 인덱스
        // left: 2N + 1
        int leftChild = 2 * idx + 1;
        // right: 2N + 2
        int rightChild = 2 * idx + 2;

        // find larger one, +자손 인덱스 존재 여부 확인.
        // index change
        if (leftChild < len && arr[leftChild] > arr[largest])
            largest = leftChild;
        if (rightChild < len && arr[rightChild] > arr[largest])
            largest = rightChild;

        if (largest == idx)
            break;

        std::swap<int>(arr[idx], arr[largest]);

        idx = largest;
    }
}

// heap sort
void HeapSort(int* arr, int len)
{
    // 힙구조로 변환.
    for (int i = len / 2 - 1; i>=0; i--)
    {
        Heapify(arr, len, i);
    }
    // 힙 정렬
    for (int i = len - 1; i > 0; i--)
    {
        // 루트 노드와 마지막 노드를 교환
        std::swap<int>(arr[0], arr[i]);

        // 힙 구조를 유지하기 위해 루트 노드부터 다시 힙으로 만들기.
        Heapify(arr, i, 0);
    }
}


int main(void)
{
    int array[] = { 5, 2, 8, 4, 1, 7, 3, 6, 9, 10, 15, 13, 14, 12, 17, 16 };
    //int array[] =
    //{
    //	1, 58, 10, 20, 56, 63, 73, 5, 28, 37,
    //	80, 61, 82, 45, 11, 66, 83, 59, 22, 64,
    //	52, 89, 94, 76, 44, 40, 75, 2, 23, 57,
    //	92, 8, 41, 96, 15, 84, 35, 69, 54, 47,
    //	90, 24, 43, 74, 34, 85, 72, 95, 18, 17,
    //	98, 9, 29, 53, 27, 79, 39, 51, 31, 16,
    //	6, 97, 26, 100, 21, 48, 33, 60, 91, 19,
    //	30, 13, 71, 78, 87, 25, 81, 4, 42, 93,
    //	49, 12, 14, 7, 62, 77, 38, 99, 88, 50,
    //	32, 46, 70, 3, 86, 68, 36, 67, 55, 65
    //};
    int len = _countof(array);

    PrintArray(array, len);
    HeapSort(array, len);
    PrintArray(array, len);
    return 0;
}


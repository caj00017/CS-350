/*
* @author Chris Jones
* @date 9/11/2024
* @brief Performs a simple bubble sort on an integer array
*/

#include <stdio.h>
void bubble_sort(int array[], size_t size);
int isSorted(int array[], size_t size);

/*
 * @brief Performs a simple bubble sort on the parameter array
 * @param array The array to be sorted
 * @param size The size of the array
 */
void bubble_sort(int array[], size_t size) {

    while (isSorted(array, size) == 0) {
        for (size_t i = 0; i < size - 1; i++) {
                if (array[i] > array[i + 1]) {
                    int oldValue = array[i+1];
                    array[i + 1] = array[i];
                    array[i] = oldValue;
            }
        }
    }
}

/*
 * @brief Tests whether the parameter array is sorted in ascending order
 * @param array The array to be tested
 * @param size The size of the array
 * @return An int indicating whether or not the array is sorted (0 false, 1 true)
 */
int isSorted(int array[], size_t size) {
   for (size_t i = 0; i < size - 1; i++) {
        if (array[i] > array[i+1])
            return 0;
    }
    return 1;
}

/*
* @brief Program entry
* @return Status code
*/
int main(void)
{
    int array[] = {1, 7, 8, 4, 6, 5, 9, 3, 2};
    size_t size = sizeof(array) / sizeof(array[0]);

    puts("Unsorted array: ");
    for (size_t i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    
    puts("\nSorted array: ");
    bubble_sort(array, size);
    for (size_t i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }

    return 0;
}
/*
 * Author: Christopher Jones
 * 9/11/2024
 * This class implements a simple bubble sort algorithm for Integer arrays. 
 */

public class BubbleSort {

    /*
     * @brief Performs a simple bubble sort on the parameter array
     * @param array The array to be sorted
     * @return The sorted array.
     */
    public static int[] sort(int[] array) {

        int[] result = array;

        while (!isSorted(array)) {
            for (int i = 0; i < array.length - 1; i++) {
                    if (array[i] > array[i + 1]) {
                        int oldValue = array[i+1];
                        array[i + 1] = array[i];
                        array[i] = oldValue;
                }
            }
        }

        return result;
    }

    /*
     * @brief Tests whether the parameter array is sorted in ascending order
     * @param array The array to be tested
     * @return A boolean indicating whether or not the array is sorted
     */
    public static boolean isSorted(int[] array) {
        for (int i = 0; i < array.length - 1; i++) {
            if (array[i] > array[i+1])
                return false;
        }
        return true;
    }

    /*
     * @brief Prints the parameter array to the console
     * @param array The array to be printed
     */
    public static void printArray(int[] array) {
        System.out.print("{  ");
        for (int i = 0; i < array.length; i++) {
            System.out.print(array[i] + " ");
        }
        System.out.print(" }");
    }

    // @brief Program entry; test methods
    public static void main(String[] args) {
        int[] array = new int[9];
        for (int i = 0; i < array.length; i++) {
            array[i] = (int) Math.round(Math.random() * 10);
        }

        System.out.println("Unsorted array: ");
        printArray(array);

        array = sort(array);
        System.out.println("\nSorted array: ");
        printArray(array);
    }

}
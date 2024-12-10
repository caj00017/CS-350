/*
 * Author: Christopher Jones
 * 9/12/2024
 * This class implements a simple bubble sort algorithm for String arrays. 
 */

public class StringSort {

    /*
     * @brief Performs a simple bubble sort on the parameter array
     * @param array The array to be sorted
     * @return The sorted array.
     */
    public static String[] bubble_sort(String[] array) {
        while (!isSorted(array)) {
            for (int i = 0; i < array.length - 1; i++) {
                    if (array[i].charAt(0) > array[i + 1].charAt(0)) {
                        String oldValue = array[i+1];
                        array[i + 1] = array[i];
                        array[i] = oldValue;
                }
            }
        }
        return array;
    }

    /*
     * @brief Tests whether the parameter array is sorted in ascending order
     * @param array The array to be tested
     * @return A boolean indicating whether or not the array is sorted
     */
    public static boolean isSorted(String[] array) {
        for (int i = 0; i < array.length - 1; i++) {
            if (array[i].charAt(0) > array[i+1].charAt(0))
                return false;
        }
        return true;
    }

    /*
     * @brief Prints the parameter array to the console
     * @param array The array to be printed
     */
    public static void print(String[] array) {
        System.out.print("{  ");
        for (int i = 0; i < array.length; i++) {
            System.out.print(array[i] + ", ");
        }
        System.out.print(" }");
    }

    // @brief Program entry; test methods
    public static void main(String[] args) {
        String[] foods = {
            "Hamburger",
            "French Fries",
            "Mac and Cheese",
            "Sandwich",
            "Ice Cream",
            "Cucumber",
            "Orange"
        };

        System.out.println("Unsorted Array: ");
        print(foods);

        foods = bubble_sort(foods);
        System.out.println("\nSorted Array: ");
        print(foods);
    }
}



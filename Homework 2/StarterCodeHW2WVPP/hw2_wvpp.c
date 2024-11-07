/**
 * @file hw2_wvpp.c
 * @brief Main file for Homework 2
 * @author Christopher Jones
 * @version 2
 */

#include "hw2_wvpp.h"
#include <stdio.h>

struct node {
	char* county_name;
	char* FIPS;
	char* seat;
	int population;
	int area;
	struct node* nextPtr;
};

/**
* @brief Function to return the name of the programmer
* @return String with the name of the programmer
*/
const char* get_programmer_name(void) {
	return "Christopher Jones";
}

/**
* @brief Removes whitespace from the leading and trailing ends of a string
* @param untrimmed String to remove whitespace from
* @return New string with whitespace removed
*/
char* trim(const char* untrimmed) {
	if (untrimmed == NULL) {
		return NULL;
	}

	char* newString = malloc(sizeof(untrimmed));
	if (newString == NULL) {
		puts("Could not allocate memory!");
		exit(1);
	}

	// This logic is definitely wrong. Will come back to it later.
	size_t size = sizeof(untrimmed) / sizeof(untrimmed[0]);
	for (size_t i = 0; i < size; i++) {
		if (isspace(untrimmed[i]) == 0) {
			newString[i] = untrimmed[i];
		}
	}

	return newString;
}

/**
 * @brief Returns substring of original string
 * @param source String to take substring from
 * @param start_index Starting index for substring (character is included in result)
 * @param end_index Ending index for substring (substring ends at character immediately before this index)
 * @return New string containing substring
 */
char* substring(const char* source, unsigned int start_index, unsigned int end_index) {
	if (source == NULL) {
		return NULL;
	}
	// directions say if start or end index is INVALID, return null. I interpreted this as if they are null, but this may not be true.
	if (start_index == NULL || end_index == NULL) {
		return NULL;
	}

	char* substring = malloc((end_index - start_index + 1) * sizeof(char));
	if (substring == NULL) {
		puts("Could not allocate memory!");
		exit(1);
	}

	int j;
	for (int i = start_index; i < end_index; i++) {
		j = 0;
		substring[j] = source[i];
		j++;
	}

	return substring;
}

/**
 * @brief Creates a new linked list
 * @return Pointer to new list
*/
struct list* create_list(void) {
	struct list* newList = malloc(sizeof(struct list));
	if (newList == NULL) {
		puts("Could not allocate memory!");
		exit(1);
	}

	// STEP G2: Initialize all members of the created instance of the struct list type.
	newList->headPtr = NULL;

	return newList;
}

/**
 * @brief Get the head node for a linked list
 * @param listPtr Linked list to get head node for
 * @return Head node for linked list, or NULL if list is empty
*/
struct node* get_head_node(struct list* listPtr) {
	if (listPtr == NULL) {
		return NULL;
	}
	return listPtr->headPtr;
}

/**
 * @brief Get county name from specified node
 * @param nodePtr Node to get county name from
 * @return Name of county
*/
const char* get_county_name(struct node* nodePtr) {
	if (nodePtr == NULL) {
		return NULL;
	}
	return nodePtr->county_name;
}

/**
 * @brief Get FIPS Code from specified node
 * @param nodePtr Node to get FIPS Code from
 * @return FIPS Code, or NULL if node is invalid
*/
const char* get_fips_code(struct node* nodePtr) {
	if (nodePtr == NULL) {
		return NULL;
	}
	return nodePtr->FIPS;
}

/**
 * @brief Get seat from specified node
 * @param nodePtr Node to get seat from
 * @return Seat, or NULL if node is invalid
*/
const char* get_seat(struct node* nodePtr) {
	if (nodePtr == NULL) {
		return NULL;
	}
	return nodePtr->seat;
}

/**
 * @brief Get population from specified node
 * @param nodePtr Node to get population from
 * @return Population, or -999 if node is invalid
*/
int get_population(struct node* nodePtr) {
	if (nodePtr == NULL) {
		return -1;
	}
	return nodePtr->population;
}

/**
 * @brief Get area from specified node
 * @param nodePtr Node to get area from
 * @return Area, or -999 if node is invalid
*/
int get_area(struct node* nodePtr) {
	if (nodePtr == NULL) {
		return -1;
	}
	return nodePtr->area;
}

/**
 * @brief Get populationd density (population/area) for specified node
 * @param nodePtr Node to get population density for
 * @return Number of people per square mile, or -999 if node is invalid
*/
double get_population_density(struct node* nodePtr) {
	if (nodePtr == NULL) {
		return -1.0;
	}
	return (double)nodePtr->population / (double)nodePtr->area;
}

/**
 * @brief Get next node for specified node
 * @param nodePtr Node to get next node for
 * @return Next node, or NULL if there are no more nodes in the linked list
*/
struct node* get_next_node(struct node* nodePtr) {
	if (nodePtr == NULL) {
		return NULL;
	}
	return nodePtr->nextPtr;
}

/**
 * @brief Create new node to represent a county
 * @param county_name Name of county
 * @param fips_code FIPS Code
 * @param seat Seat of county
 * @param population Population of county
 * @param area Area of county in square miles
 * @return New node loaded with data for the county
*/
struct node* create_county(const char* county_name, const char* fips_code, const char* seat, int population, int area) {
	struct node* newNode = malloc(sizeof(struct node));
	if (newNode == NULL) {
		puts("Could not allocate memory!");
		exit(1);
	}

	newNode->county_name = county_name;
	newNode->FIPS = fips_code;
	newNode->seat = seat;
	newNode->population = population;
	newNode->area = area;
	newNode->nextPtr = NULL;

	return newNode;
}

/**
 * @brief Add new county node to list, leaving list sorted in descending order by population density
 * @param listPtr Linked list to add county to
 * @param nodePtr Node containing county data
*/
void add_and_sort_county(struct list* listPtr, struct node* nodePtr) {
	if (listPtr == NULL || nodePtr == NULL) {
		return;
	}

	if (listPtr->headPtr == NULL || get_population_density(nodePtr) > get_population_density(listPtr->headPtr)) {
		nodePtr->nextPtr = listPtr->headPtr;
		listPtr->headPtr = nodePtr;
		return;
	}

	struct node* currentNodePtr = listPtr->headPtr;
	while (currentNodePtr->nextPtr != NULL &&
		get_population_density(currentNodePtr->nextPtr) >= get_population_density(nodePtr)) {
		currentNodePtr = currentNodePtr->nextPtr;
	}

	nodePtr->nextPtr = currentNodePtr->nextPtr;
	currentNodePtr->nextPtr = nodePtr;
}

/**
 * @brief Process a line of data from input file
 * @param data Line of data to process
 * @return New node storing data from the line
 */
struct node* process_input_line(const char* data) {
	if (data == NULL) { 
		return NULL;
	}

	

}

/**
 * @brief Load counties from file, storing them each as nodes in linked list
 * @param listPtr Linked list to store counties in as nodes
 * @param filename name of fixed-width column text file to load counties from
*/
void load_counties(struct list* listPtr, const char* filename) {
	if (listPtr == NULL) {
		return;
	}

	// This one either.
}

/**
 * @brief Delete node from list by its county name
 * @param listPtr Linked lst to delete from
 * @param county_name Name of county for node to be deleted
 * @return 0 if successfully deleted, 1 if county did not exist
*/
int delete_by_county_name(struct list* listPtr, const char* county_name) {
	if (listPtr == NULL) {
		return 2;
	}

	// Remaining code goes here.
}

/**
 * @brief Save counties from linked list to CSV file
 * @param listPtr linked list containing counties to be saved
 * @param filename CSV file to save counties in
*/
void save_counties(struct list* listPtr, const char* filename) {
	if (listPtr == NULL) {
		return;
	}

	// Remaining code goes here.
}

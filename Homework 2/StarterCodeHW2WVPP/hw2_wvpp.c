/**
 * @file hw2_wvpp.c
 * @brief Main file for Homework 2
 * @author Christopher Jones
 * @version 2
 */

#include "hw2_wvpp.h"
#include <stdio.h>

// create node structure for county fields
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

	// return null if untrimmed string is null
	if (untrimmed == NULL) {
		return NULL;
	}

	// find first non whitespace character index
	int first_nonspace = 0;
	while (isspace(untrimmed[first_nonspace])) {
		first_nonspace++;
	}

	// move characters to new string so values can be manipulated
	size_t chars_to_move = strlen(untrimmed) - (size_t)first_nonspace;

	char* trimmedPtr = (char*)malloc(sizeof(char) * chars_to_move);
	if (trimmedPtr == NULL) {
		puts("Could not allocate memory!");
		exit(1);
	}

	// copy memory for trimmed string
	memcpy(trimmedPtr, &untrimmed[first_nonspace], chars_to_move);

	// null terminate the moved chars
	for (size_t i = chars_to_move; i < strlen(trimmedPtr); i++) {
		trimmedPtr[i] = '\0';
	}

	// frim the trailing
	size_t position_tail = strlen(trimmedPtr) - (size_t)1;
	while (position_tail >= 0 && isspace(trimmedPtr[position_tail]))
	{
		trimmedPtr[position_tail] = '\0';
		position_tail--;
	}

	return trimmedPtr;
}

/**
 * @brief Returns substring of original string
 * @param source String to take substring from
 * @param start_index Starting index for substring (character is included in result)
 * @param end_index Ending index for substring (substring ends at character immediately before this index)
 * @return New string containing substring
 */
char* substring(const char* source, unsigned int start_index, unsigned int end_index) {
	
	// return NULL if source is NULL
	if (source == NULL) {
		return NULL;
	}

	// if start or end index are invalid, return null
	if (end_index > strlen(source) || start_index >= end_index) {
		return NULL;
	}

	// get length from start and end index.
	size_t length = end_index - start_index;

	// allocate memory for substring based on length
	char* substring = malloc((length + 1) * sizeof(char));

	// exit if memory could not be allocated
	if (substring == NULL) {
		puts("Could not allocate memory!");
		exit(1);
	}

	// copy the substring, include null terminator
	strncpy(substring, source + start_index, length);
	substring[length] = '\0';

	// return the new substring
	return substring;
}

/**
 * @brief Creates a new linked list
 * @return Pointer to new list
*/
struct list* create_list(void) {

	// allocate memory for new list
	struct list* newList = malloc(sizeof(struct list));

	// return NULL if memory cannot be allocated
	if (newList == NULL) {
		puts("Could not allocate memory!");
		exit(1);
	}

	// initialize headPtr member
	newList->headPtr = NULL;

	// return the new List pointer
	return newList;
}

/**
 * @brief Get the head node for a linked list
 * @param listPtr Linked list to get head node for
 * @return Head node for linked list, or NULL if list is empty
*/
struct node* get_head_node(struct list* listPtr) {

	// return head of the List if the List exists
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

	// return county name if the node exists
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

	// return FIPS code if the node exists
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

	// return the county seat if the node exists
	if (nodePtr == NULL) {
		return NULL;
	}
	return nodePtr->seat;
}

/**
 * @brief Get population from specified node
 * @param nodePtr Node to get population from
 * @return Population, or -1 if node is invalid
*/
int get_population(struct node* nodePtr) {

	// return the population if node is valid
	if (nodePtr == NULL) {
		return -1;
	}
	return nodePtr->population;
}

/**
 * @brief Get area from specified node
 * @param nodePtr Node to get area from
 * @return Area, or -1 if node is invalid
*/
int get_area(struct node* nodePtr) {

	// return the area if node is valid
	if (nodePtr == NULL) {
		return -1;
	}
	return nodePtr->area;
}

/**
 * @brief Get population density (population/area) for specified node
 * @param nodePtr Node to get population density for
 * @return Number of people per square mile, or -1.0 if node is invalid
*/
double get_population_density(struct node* nodePtr) {

	// check for invalid node
	if (nodePtr == NULL) {
		return -1.0;
	}

	// calculate + return population density 
	return (double)nodePtr->population / (double)nodePtr->area;
}

/**
 * @brief Get next node for specified node
 * @param nodePtr Node to get next node for
 * @return Next node, or NULL if there are no more nodes in the linked list
*/
struct node* get_next_node(struct node* nodePtr) {

	// return next node if node exists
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
	
	// allocate memory for new node
	struct node* newNode = malloc(sizeof(struct node));

	// exit if memory could not be allocated
	if (newNode == NULL) {
		puts("Could not allocate memory!");
		exit(1);
	}

	// initialize members
	newNode->county_name = county_name;
	newNode->FIPS = fips_code;
	newNode->seat = seat;
	newNode->population = population;
	newNode->area = area;
	newNode->nextPtr = NULL;

	// return new node
	return newNode;
}

/**
 * @brief Add new county node to list, leaving list sorted in descending order by population density
 * @param listPtr Linked list to add county to
 * @param nodePtr Node containing county data
*/
void add_and_sort_county(struct list* listPtr, struct node* nodePtr) {

	// if list or node is null, do nothing
	if (listPtr == NULL || nodePtr == NULL) {
		return;
	}

	// if head is null, OR the new node's population density is higher than the head's
	if (listPtr->headPtr == NULL || get_population_density(nodePtr) > get_population_density(listPtr->headPtr)) {
		
		// new node's next is the old head of the list 
		nodePtr->nextPtr = listPtr->headPtr;

		// new head of the list is the new node (since its pd is greater)
		listPtr->headPtr = nodePtr;

		return;
	}

	// initialize current node pointer to list head
	struct node* currentNodePtr = listPtr->headPtr;

	// iterate through the list searching for a greater (or equal) population density 
	while (currentNodePtr->nextPtr != NULL &&
		get_population_density(currentNodePtr->nextPtr) >= get_population_density(nodePtr)) {
		currentNodePtr = currentNodePtr->nextPtr;
	}

	// new node's next gets the current node's next
	nodePtr->nextPtr = currentNodePtr->nextPtr;

	// current node's next becomes the new node
	currentNodePtr->nextPtr = nodePtr;
}

/**
 * @brief Process a line of data from input file
 * @param data Line of data to process
 * @return New node storing data from the line
 */
struct node* process_input_line(const char* data) {

	// if there is no data, return NULL
	if (data == NULL) { 
		return NULL;
	}

	// split data into columns for each member and trim whitespace
	char* county_name = trim(substring(data, 0, 15));
	char* FIPS = trim(substring(data, 16, 18));
	char* seat = trim(substring(data, 27, 45));
	char* population_string = trim(substring(data, 48, 57));
	char* area_string = trim(substring(data, 60, 63));

	// convert to int for int members
	int population = atoi(population_string);
	int area = atoi(area_string);

	// create new county with processed members and return
	struct node* countyNode = create_county(county_name, FIPS, seat, population, area);
	return countyNode;
}

/**
 * @brief Load counties from file, storing them each as nodes in linked list
 * @param listPtr Linked list to store counties in as nodes
 * @param filename name of fixed-width column text file to load counties from
*/
void load_counties(struct list* listPtr, const char* filename) {

	// if the list is null, do nothing
	if (listPtr == NULL) {
		return;
	}

	// open file for reading
	FILE* filePtr = fopen(filename, "r");

	// if file could not be opened, do nothing
	if (filePtr == NULL) {
		return;
	}

	// create file input variable to be used with each county
	char file_input[80];
	
	// skip first line
	fgets(file_input, 80, filePtr);

	// iterate through file contents
	while (fgets(file_input, 80, filePtr) != NULL) {

		// process each county from input line
		struct node* currentCountyPtr = process_input_line(file_input);

		// add county to list
		add_and_sort_county(listPtr, currentCountyPtr);
	}

	// close file
	fclose(filePtr);
	filePtr = NULL;
}

/**
 * @brief Delete node from list by its county name
 * @param listPtr Linked lst to delete from
 * @param county_name Name of county for node to be deleted
 * @return 0 if successfully deleted, 1 if county did not exist
*/
int delete_by_county_name(struct list* listPtr, const char* county_name) {
	
	// return 2 if list is null
	if (listPtr == NULL) {
		return 2;
	}

	// return 1 if there are no nodes in the list
	if (listPtr->headPtr == NULL) {
		return 1;
	}

	// create current node for iteration, initialize to head
	struct node* currentNodePtr = listPtr->headPtr;

	// if head matches county name,
	if (strcmp(currentNodePtr->county_name, county_name) == 0) {

		// and it's the only node,
		if (currentNodePtr->nextPtr == NULL) {

			// remove the head.
			listPtr->headPtr == NULL;
			return 0;
		}

		// if it isn't the only node,
		else {

			// remove the head and cover its space
			struct node* tempPtr = listPtr->headPtr;
			listPtr->headPtr = currentNodePtr->nextPtr;	
			free(tempPtr);
			tempPtr = NULL;
			return 0;
		}
	}
	currentNodePtr = currentNodePtr->nextPtr;

	// for each node in the list
	while (currentNodePtr->nextPtr != NULL) {

		// if the next node matches the county name,
		if (strcmp(currentNodePtr->nextPtr->county_name, county_name) == 0) {
			
			// remove the node and cover its space
			struct node* tempPtr = currentNodePtr->nextPtr;
			currentNodePtr->nextPtr = currentNodePtr->nextPtr->nextPtr;
			free(tempPtr);
			tempPtr = NULL;
			return 0;
		}
		currentNodePtr = currentNodePtr->nextPtr;
	}

	// return 1 if the county name was never found
	return 1;
}

/**
 * @brief Save counties from linked list to CSV file
 * @param listPtr linked list containing counties to be saved
 * @param filename CSV file to save counties in
*/
void save_counties(struct list* listPtr, const char* filename) {

	// if list is NULL, do nothing
	if (listPtr == NULL) {
		return;
	}

	// open file for writing
	FILE* filePtr = fopen(filename, "w");

	// if file could not be opened, do nothing
	if (filePtr == NULL) {
		return;
	}

	// add header line to the file
	fputs("County Name,FIPS Code,Seat,Population,Area,Population Density\n", filePtr);

	// create current node for iteration and initialize to head
	struct node* currentNodePtr = listPtr->headPtr;

	// for each node in the list, 
	while (currentNodePtr != NULL) {

		// print each member of the current node
		fprintf(filePtr, "%s,%s,%s,%d,%d,%.2lf\n",
			currentNodePtr->county_name, currentNodePtr->FIPS, currentNodePtr->seat,
			currentNodePtr->population, currentNodePtr->area, get_population_density(currentNodePtr));
		currentNodePtr = currentNodePtr->nextPtr;
	}

	// close the file
	fclose(filePtr);
	filePtr = NULL;
}

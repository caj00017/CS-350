/*
*	Author: Chris Jones
*	Date: 12/10/2024
*	Purpose: Homework 3 File
*/

#include "hw3_rnp.h";
#include <time.h>;

/**
 * @brief Get name of programmer
 * @return String with the name of the programmer.
 */
const char* get_programmer_name(void) {
	return "Christopher Jones";
}

/**
 * @brief Generate a value to use in seeding the random number generator
 * @return Value for seeding random number generator
*/
unsigned int generate_seed(void) {
	return (unsigned int) time(NULL);
}

/**
 * @brief Gets a socket to use for network communication
 * @return Descriptor for open socket
*/
int get_socket(void) {
	// step 2e
}

/**
 * @brief Gets a sockaddr_in struct populated with the specified server IP and port
 * @param server_ip IPv4 address of server
 * @param server_port Port of server
 * @return Structure for use in connecting or binding to socket
*/
struct sockaddr_in get_network_socket_address(const char* server_ip, const uint16_t server_port) {
	// step 2f
}

/**
 * @brief Generates message to be sent
 * @return Message to be sent
*/
struct message generate_message(void) {

	// seed the random number generator
	srand(generate_seed);

	// create message struct
	struct message msg;

	// initialize fields
	msg.client_pid = getpid();
	msg.random_number = rand();

	// return struct
	return msg;
}

/**
 * @brief Generates multiple new messages
 * @param message_count Number of messages to generate
 * @return Array of generated messages
 */
struct message* generate_multiple_messages(const unsigned int message_count) {
	
	// create message ptr
	struct message* msgs = malloc(sizeof(struct message) * message_count);

	// throw error if malloc fails
	if (msgs == NULL) {
		printf("[PID: %d] ERROR: %s", getpid(), strerror(errno));
		exit(EXIT_MALLOC_FAILED);
	}
	
	// generate specified # of messages
	for (int i = 0; i < message_count; i++) {
		msgs[i] = generate_message();
	}

	// return ptr
	return msgs;
}

/**
 * @brief Sends one messages to server over specified socket
 * @param message Message to send
 * @return Number of bytes sent
 */
ssize_t send_message(int socket_descriptor, struct message* message) {
	// step 2i
}


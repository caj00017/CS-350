// CS 350 Homework #3: Random Numbers Problem
// Version 1.1
// Place this file in the same directory as your own source code and add it to your project.
// DO NOT MODIFY THE CONTENTS OF THIS FILE.

#pragma once

// Patch IntelliSense issues for _Float types on Visual Studio with WSL
#ifdef __INTELLISENSE__
	#ifndef INTELLISENSE_FLOAT_FIX
		#define INTELLISENSE_FLOAT_FIX 1
		typedef float _Float32;
		typedef double _Float64;
		typedef long double _Float128;
		typedef double _Float32x;
		typedef long double _Float64x;
	#endif
#endif

// Include header files
#include "ctest.h"
#include <sys/types.h>
#include <netinet/in.h>

// Define constants
#define RESULT_HANDLE_ACCEPTED_CLIENT_CONNECTION 18671
#define RESULT_WAIT_FOR_CLIENT_CONNECTIONS 18673

/**
 * @brief Message being sent from client to server
*/
typedef struct message
{
	/**
	 * @brief PID of client sending the message
	*/
	pid_t client_pid;

	/**
	 * @brief Random number being sent
	*/
	int random_number;
} message;

/**
 * @brief Get name of programmer
 * @return String with the name of the programmer.
 */
const char* get_programmer_name(void);

/**
 * @brief Generate a value to use in seeding the random number generator
 * @return Value for seeding random number generator
*/
unsigned int generate_seed(void);

/**
 * @brief Gets a socket to use for network communication
 * @return Descriptor for open socket
*/
int get_socket(void);

/**
 * @brief Gets a sockaddr_in struct populated with the specified server IP and port
 * @param server_ip IPv4 address of server
 * @param server_port Port of server
 * @return Structure for use in connecting or binding to socket
*/
struct sockaddr_in get_network_socket_address(const char* server_ip, const uint16_t server_port);

/**
 * @brief Generates message to be sent
 * @return Message to be sent
*/
struct message generate_message(void);

/**
 * @brief Generates multiple new messages
 * @param message_count Number of messages to generate
 * @return Array of generated messages
 */
struct message* generate_multiple_messages(const unsigned int message_count);

/**
 * @brief Sends one messages to server over specified socket
 * @param message Message to send
 * @return Number of bytes sent
 */
ssize_t send_message(int socket_descriptor, struct message* message);

/**
 * @brief Sends multiple messages to server over specified socket
 * @param messages Array of messages to send
 * @param message_count Number of messages to send
 * @param message_delay Number of seconds to wait between sending each message
 * @return Total number of bytes sent from all messages
 */
ssize_t send_multiple_messages(int socket_descriptor, struct message* messages, const unsigned int message_count, const unsigned int message_delay);

/**
 * @brief Runs client for sending message
 * @param message_count Number of messages to be sent
 * @param server_ip IPv4 address of server to send messages to
 * @param server_port Port of server to send messages to
 * @param message_delay Number of seconds to wait between sending each message
*/
void run_client(const char* server_ip, const uint16_t server_port, const unsigned int message_count, const unsigned int message_delay);

/**
 * @brief Fork clients for sending messages
 * @param server_ip IPv4 address of server to send messages to
 * @param server_port Port of server to send messages to
 * @param client_count Number of forked clients to send messages
 * @param message_count Number of messages to be sent
 * @param message_delay Number of seconds to wait between sending each message
*/
void fork_clients(const char* server_ip, const uint16_t server_port, const unsigned int client_count, const unsigned int message_count, const unsigned int message_delay);

/**
 * @brief Receives messages over an accepted connection
 * @param connection_descriptor  Connection to receive messages from
 * @return Number of received messages
*/
int receive_messages(int connection_descriptor);

/**
 * @brief Waits for and then accepts incoming connection from one client
 * @param socket_descriptor Socket to wait for connection on
 * @return Descriptor for accepted connection, or -1 if there was an error
*/
int accept_connection(int socket_descriptor);

/**
 * @brief Handles an already accepted client connection
 * @param socket_descriptor Descriptor for listening socket
 * @param connection_descriptor Descriptor for accepted connection
*/
void handle_accepted_client_connection(int socket_descriptor, int connection_descriptor);

/**
 * @brief Fork process to handle incoming client connection
 * @param socket_descriptor Descriptor for listening socket
 * @param connection_descriptor Descriptor for accepted connection
*/
void fork_client_connection_handler(int socket_descriptor, int connection_descriptor);


/**
 * @brief Waiting listening for incoming connections
 * @param socket_descriptor Socket to wait for connection on
 * @param client_count Number of forked clients that will send messages
 * @param message_count Number of messages that will be sent
 * @param message_delay Number of seconds to wait between sending each message
*/
void wait_for_client_connections(int socket_descriptor, const unsigned int client_count, const unsigned int message_count, const unsigned int message_delay);

/**
 * @brief Runs server for receiving messages
 * @param server_ip IPv4 address for server to listen on
 * @param server_port Port for server to listen on
 * @param client_count Number of forked clients that will send messages
 * @param message_count Number of messages that will be sent
 * @param message_delay Number of seconds to wait between sending each message
 * @return Status, with 0 indicating success
*/
int run_server(const char* server_ip, const uint16_t server_port, const unsigned int client_count, const unsigned int message_count, const unsigned int message_delay);

/**
 * @brief Stores return value from the handle_accepted_client_connection function in shared memory
 * @param return_value Return value to store
 */
void store_result_handle_accepted_client_connection(int return_value);

/**
 * @brief Gets return value from the handle_accepted_client_connection function stored in shared memory
 * @return Stored value in shared memory
 */
int get_result_handle_accepted_client_connection(void);

/**
 * @brief Initialize shared memory for storing return value from the wait_for_client_connections function
 */
void initialize_result_wait_for_client_connections(void);

/**
 * @brief Stores return value from the wait_for_client_connections function in shared memory, adding to existing value
 * @param return_value Return value to store
 */
void store_result_wait_for_client_connections(int return_value);

/**
 * @brief Gets return value from the wait_for_client_connections function stored in shared memory
 * @return Stored value in shared memory
 */
int get_result_wait_for_client_connections(void);
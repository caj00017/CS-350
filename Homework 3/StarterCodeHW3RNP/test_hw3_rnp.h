/**
 * @file test_hw3_rnp.h
 * @brief Tests header file for CS 350 Homework #3: Random Numbers Problem
 * @author Brian Powell
 * @version 3.0
 *
 * Place this file in the same directory as your own source code and add it to your project.
 *
 * DO NOT MODIFY THE CONTENTS OF THIS FILE.
 */

#pragma once

// Include header files
#include "hw3_rnp.h"
#include <sys/select.h>

// Define constants
#define UNIMPLEMENTED_RETURN_INT -999
#define UNIMPLEMENTED_RETURN_DOUBLE -999.0
#define UNIMPLEMENTED_RETURN_UNSIGNED_INT 0
#define UNIMPLEMENTED_RETURN_POINTER NULL

/**
 * @brief Runs unit tests
 * @param server_ip Server IP to test
 * @param server_port Server port to test
 */
void run_tests(const char* server_ip, uint16_t server_port);

/**
 * @brief Test Step 2c: get_programmer_name function
*/
void test_2c_get_programmer_name(void);

/**
 * @brief Test Step 2d: generate_seed function with a single process
 */
void test_2d_generate_seed_single_process(void);

/**
 * @brief Test Step 2d: generate_seed function with multiple processes
 */
void test_2d_generate_seed_multiple_processes(void);

/**
 * @brief Test Step 2e: get_socket function
 */
void test_2e_get_socket(void);

/**
 * @brief Test Step 2f: build_socket_settings function
 */
void test_2f_get_network_socket_address(void);

/**
 * @brief Test Step 2g: generate_message function
 */
void test_2g_generate_message(void);

/**
 * @brief Test Step 2h: generate_multiple_messages function
 */
void test_2h_generate_multiple_messages(void);

/**
 * @brief Test Step 2i: send_message function
 */
void test_2i_send_message(void);

/**
 * @brief Test Step 2j: send_multiple_messages function
 */
void test_2j_send_multiple_messages(void);

/**
 * @brief Test Step 2k: run_client function
 */
void test_2k_run_client(void);

/**
 * @brief Test Step 2l: fork_clients function
 */
void test_2l_fork_clients(void);

/**
 * @brief Test Step 2m: receive_messages function
 */
void test_2m_receive_messages(void);

/**
 * @brief Test Step 2n: accept_connection function
 */
void test_2n_accept_connection(void);

/**
 * @brief Test Step 2o: handle_accepted_client_connection function
 */
void test_2o_handle_accepted_client_connection(void);

/**
 * @brief Test Step 2p: fork_client_connection_handler function with a valid connection
 */
void test_2p_fork_client_connection_handler_valid_connection(void);

/**
 * @brief Test Step 2p: fork_client_connection_handler function with an invalid connection
 */
void test_2p_fork_client_connection_handler_invalid_connection(void);

/**
 * @brief Test Step 2q: wait_for_client_connections function
 */
void test_2q_wait_for_client_connections(void);

/**
 * @brief Test Step 2r: run_server function
 */
void test_2r_run_server(void);

/**
 * @brief Get name of programmer
 * @return String with the name of the programmer.
 */
const char* helper_get_programmer_name(void);

/**
 * @brief Generate a value to use in seeding the random number generator
 * @return Value for seeding random number generator
*/
unsigned int helper_generate_seed(void);

/**
 * @brief Gets a socket to use for network communication
 * @return Descriptor for open socket
*/
int helper_get_socket(void);

/**
 * @brief Builds a sockaddr_in struct for the specified server IP and port
 * @param server_ip IPv4 address of server
 * @param server_port Port of server
 * @return Structure for use in connecting or binding to socket
*/
struct sockaddr_in helper_get_network_socket_address(const char* server_ip, uint16_t server_port);

/**
 * @brief Generates message to be sent
 * @return Message to be sent
*/
struct message helper_generate_message(void);

/**
 * @brief Generates multiple new messages
 * @param message_count Number of messages to generate
 * @return Array of generated messages
 */
struct message* helper_generate_multiple_messages(const unsigned int message_count);

/**
 * @brief Sends one messages to server over specified socket
 * @param message Message to send
 * @return Number of bytes sent
 */
ssize_t helper_send_message(int socket_descriptor, struct message* message);

/**
 * @brief Sends multiple messages to server over specified socket
 * @param messages Array of messages to send
 * @param message_count Number of messages to send
 * @param message_delay Number of seconds to wait between sending each message
 * @return Total number of bytes sent from all messages
 */
ssize_t helper_send_multiple_messages(int socket_descriptor, struct message* messages, const unsigned int message_count, const unsigned int message_delay);

/**
 * @brief Runs client for sending message
 * @param message_count Number of messages to be sent
 * @param server_ip IPv4 address of server to send messages to
 * @param server_port Port of server to send messages to
 * @param message_delay Number of seconds to wait between sending each message
*/
void helper_run_client(const char* server_ip, const uint16_t server_port, const unsigned int message_count, const unsigned int message_delay);

/**
 * @brief Fork clients for sending messages
 * @param server_ip IPv4 address of server to send messages to
 * @param server_port Port of server to send messages to
 * @param client_count Number of forked clients to send messages
 * @param message_count Number of messages to be sent
 * @param message_delay Number of seconds to wait between sending each message
*/
void helper_fork_clients(const char* server_ip, const uint16_t server_port, const unsigned int client_count, const unsigned int message_count, const unsigned int message_delay);

/**
 * @brief Receives messages over an accepted connection
 * @param connection_descriptor  Connection to receive messages from
 * @return Number of received messages
*/
int helper_receive_messages(int connection_descriptor);

/**
 * @brief Waits for and then accepts incoming connection from one client
 * @param socket_descriptor Socket to wait for connection on
 * @return Descriptor for accepted connection, or -1 if there was an error
*/
int helper_accept_connection(int socket_descriptor);

/**
 * @brief Handles an already accepted client connection
 * @param socket_descriptor Descriptor for listening socket
 * @param connection_descriptor Descriptor for accepted connection
*/
void helper_handle_accepted_client_connection(int socket_descriptor, int connection_descriptor);

/**
 * @brief Fork process to handle incoming client connection
 * @param socket_descriptor Descriptor for listening socket
 * @param connection_descriptor Descriptor for accepted connection
*/
void helper_fork_client_connection_handler(int socket_descriptor, int connection_descriptor);

/**
 * @brief Waiting listening for incoming connections
 * @param socket_descriptor Socket to wait for connection on
 * @param client_count Number of forked clients that will send messages
 * @param message_count Number of messages that will be sent
 * @param message_delay Number of seconds to wait between sending each message
*/
void helper_wait_for_client_connections(int socket_descriptor, const unsigned int client_count, const unsigned int message_count, const unsigned int message_delay);

/**
 * @brief Runs server for receiving messages
 * @param server_ip IPv4 address for server to listen on
 * @param server_port Port for server to listen on
 * @param client_count Number of forked clients that will send messages
 * @param message_count Number of messages that will be sent
 * @param message_delay Number of seconds to wait between sending each message
 * @return Status, with 0 indicating success
*/
int helper_run_server(const char* server_ip, const uint16_t server_port, const unsigned int client_count, const unsigned int message_count, const unsigned int message_delay);

/**
 * @brief Builds a fd_set instance with the given socket descriptor
 * @param socket_descriptor Socket descriptor to monitor
 * @return fd_set instance
 */
fd_set testsupport_build_fd_set(int socket_descriptor);

/**
 * @brief Build a timeval instance representing the given number of seconds
 * @param seconds Number of seconds
 * @return timeval instance
 */
struct timeval testsupport_build_timeval(int seconds);

/**
 * @brief Creates a test message with known values
 * @return Test message
 */
struct message testsupport_create_test_message(void);

/**
 * @brief Creates an array of test messages with known values
 * @param message_count Number of messages to create
 * @return Array of test messages
 */
struct message* testsupport_create_test_messages(unsigned int message_count);

/**
 * @brief Creates a test sockaddr_in struct with known values
 * @return Test sockaddr_in struct
 */
struct sockaddr_in* testsupport_create_network_socket_address(void);
